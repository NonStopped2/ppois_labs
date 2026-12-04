#include "shop/inventory/Inventory.hpp"
#include "shop/common/DuplicateEntityException.hpp"
#include "shop/common/DuplicateOperationException.hpp"
#include "shop/common/Lookup.hpp"
#include "shop/common/Validation.hpp"
#include "shop/orders/OrderBook.hpp"
#include <algorithm>

// Inventory ведёт физический остаток по SKU и резервы, привязанные к заказам.
// Резерв уменьшает доступное количество; передача заказа списывает товар со склада.
namespace shop {
// Начинает складской учёт для переданного Warehouse.
Inventory::Inventory(Warehouse warehouse) : warehouse_(std::move(warehouse)) {}
// Даёт доступ к данным склада, к которому привязаны резервы.
const Warehouse& Inventory::warehouse() const noexcept {
    return warehouse_;
}
// Возвращает учтённые складские позиции по SKU.
const std::map<std::string, StockItem>& Inventory::items() const noexcept {
    return items_;
}
// Возвращает складские резервы, сгруппированные по их ID.
const std::map<std::string, StockReservation>& Inventory::reservations() const noexcept {
    return reservations_;
}
// Возвращает журнал проведённых приходов.
const std::map<std::string, StockReceipt>& Inventory::postedReceipts() const noexcept {
    return postedReceipts_;
}
// Находит складскую позицию по SKU.
StockItem Inventory::item(std::string_view sku) const {
    return detail::get(items_, sku);
}
// Находит резерв по идентификатору.
StockReservation Inventory::reservation(std::string_view id) const {
    return detail::get(reservations_, id);
}
// Возвращает количество, ещё доступное покупателям.
std::int64_t Inventory::available(std::string_view sku) const {
    const auto found = items_.find(std::string(sku));
    return found == items_.end() ? 0 : found->second.available();
}
// Заводит складскую запись для SKU, известного каталогу.
void Inventory::addStockItem(const ProductCatalog& catalog, std::string_view sku,
                             std::int64_t reorderPoint) {
    catalog.variant(sku);
    StockItem entry(sku, 0, 0, reorderPoint);
    detail::check<DuplicateEntityException>(items_.emplace(entry.sku(), entry).second,
                                            "Остаток SKU уже заведён");
}
// Согласует пополнение остатков с записью о проведённой поставке.
void Inventory::postReceipt(const StockReceipt& receipt, const ProductCatalog& catalog) {
    const auto found = postedReceipts_.find(receipt.id());
    if (found != postedReceipts_.end()) {
        detail::check<DuplicateOperationException>(found->second.sameDocument(receipt),
                                                   "Приход с этим ID имеет другие данные");
        return;
    }
    warehouse_.assertMayReceive();
    detail::require(receipt.warehouseId() == warehouse_.id(), "Приход предназначен другому складу");
    receipt.validateForPosting();
    auto candidateItems = items_;
    for (const auto& line : receipt.lines()) {
        catalog.variant(line.sku());
        auto [entry, inserted] = candidateItems.try_emplace(line.sku(), line.sku());
        entry->second.receive(line.quantity());
    }
    auto documents = postedReceipts_;
    auto posted = receipt;
    posted.status_ = ReceiptStatus::Posted;
    documents.emplace(posted.id(), posted);
    items_.swap(candidateItems);
    postedReceipts_.swap(documents);
}
// Меняем остатки на копии. Нехватка одного SKU не оставляет резерв по остальным.
void Inventory::reserve(std::string_view id, std::string_view orderId,
                        const std::map<std::string, std::int64_t>& quantities, Timestamp now,
                        Timestamp deadline) {
    StockReservation entry(id, orderId, warehouse_.id(), quantities, now, deadline);
    detail::check<DuplicateEntityException>(
        !reservations_.contains(entry.id()) &&
            std::none_of(
                reservations_.begin(), reservations_.end(),
                [&entry](const auto& pair) { return pair.second.orderId() == entry.orderId(); }),
        "Повторный резерв или заказ");
    auto candidateItems = items_;
    for (const auto& [sku, quantity] : quantities) {
        detail::get(candidateItems, sku);
        candidateItems.at(sku).hold(quantity);
    }
    auto candidateReservations = reservations_;
    candidateReservations.emplace(entry.id(), entry);
    items_.swap(candidateItems);
    reservations_.swap(candidateReservations);
}
// Оплата подтверждает существующий резерв, физическое количество остаётся прежним.
void Inventory::confirm(std::string_view id, Timestamp now) {
    const auto key = std::string(id);
    detail::get(reservations_, key);
    reservations_.at(key).confirm(now);
}
// Продлевает срок резерва с проверкой допустимого состояния.
void Inventory::extend(std::string_view id, Timestamp now, Timestamp deadline) {
    const auto key = std::string(id);
    detail::get(reservations_, key);
    reservations_.at(key).extend(now, deadline);
}
// Отправка списывает удержанный товар, отмена и истечение возвращают его в доступный остаток.
void Inventory::finish(std::string_view id, Timestamp now, ReservationStatus target) {
    auto entry = reservation(id);
    if (target == ReservationStatus::Consumed) {
        entry.consume(now);
    } else if (target == ReservationStatus::Expired) {
        entry.expire(now);
    } else {
        entry.release(now);
    }
    auto candidateItems = items_;
    for (const auto& [sku, quantity] : entry.quantities()) {
        if (target == ReservationStatus::Consumed) {
            candidateItems.at(sku).consumeHeld(quantity);
        } else {
            candidateItems.at(sku).release(quantity);
        }
    }
    auto candidateReservations = reservations_;
    candidateReservations.at(entry.id()) = entry;
    items_.swap(candidateItems);
    reservations_.swap(candidateReservations);
}
// Возвращает удержанные единицы в свободный остаток.
void Inventory::release(std::string_view id, Timestamp now) {
    finish(id, now, ReservationStatus::Released);
}
// Снимает истёкший резерв и освобождает его количество.
void Inventory::expire(std::string_view id, Timestamp now) {
    finish(id, now, ReservationStatus::Expired);
}
// При передаче заказа списываем одновременно физический и удержанный остатки.
void Inventory::consume(std::string_view id, Timestamp now) {
    finish(id, now, ReservationStatus::Consumed);
}
// Добавляет пригодные после возврата единицы к физическому остатку.
void Inventory::restock(const std::map<std::string, std::int64_t>& quantities) {
    auto candidate = items_;
    for (const auto& [sku, quantity] : quantities) {
        detail::get(candidate, sku);
        candidate.at(sku).receive(quantity);
    }
    items_.swap(candidate);
}
// Пересчёт физического остатка должен сохранить уже выданные резервы.
void Inventory::applyStockCount(std::string_view sku, std::int64_t actual) {
    const auto key = std::string(sku);
    detail::get(items_, key);
    items_.at(key).applyCount(actual);
}
// Находит позиции, доступный остаток которых ниже порога пополнения.
std::map<std::string, std::int64_t> Inventory::replenishmentNeeds() const {
    std::map<std::string, std::int64_t> result;
    for (const auto& [sku, entry] : items_) {
        if (entry.available() < entry.reorderPoint()) {
            result.emplace(sku, entry.reorderPoint() - entry.available());
        }
    }
    return result;
}
// Сверяет количества и связи действующих резервов.
std::vector<std::string> Inventory::auditReservations() const {
    std::map<std::string, std::int64_t> held;
    std::vector<std::string> issues;
    for (const auto& [id, entry] : reservations_) {
        if (!entry.live()) {
            continue;
        }
        for (const auto& [sku, quantity] : entry.quantities()) {
            held[sku] = detail::addNonnegative(held[sku], quantity);
        }
    }
    for (const auto& [sku, entry] : items_) {
        if (entry.reserved() != held[sku]) {
            issues.push_back("Несовпадение резерва: " + sku);
        }
        held.erase(sku);
    }
    for (const auto& [sku, quantity] : held) {
        issues.push_back("Резерв неизвестного остатка: " + sku);
    }
    return issues;
}
// Сверяет количества и связи действующих резервов.
std::vector<std::string> Inventory::auditReservations(const OrderBook& orders) const {
    auto issues = auditReservations();
    for (const auto& [id, entry] : reservations_) {
        const auto found = orders.orders().find(entry.orderId());
        if (found == orders.orders().end()) {
            issues.push_back("Резерв неизвестного заказа: " + id);
            continue;
        }
        const auto& order = *found->second;
        if (order.reservationId() != id || order.quantities() != entry.quantities() ||
            entry.warehouseId() != warehouse_.id() ||
            order.paymentDeadline() != entry.expiresAt()) {
            issues.push_back("Условия резерва не совпадают с заказом: " + id);
        }
        ReservationStatus expected = ReservationStatus::Held;
        switch (order.status()) {
        case OrderStatus::AwaitingPayment: break;
        case OrderStatus::Confirmed:
        case OrderStatus::InFulfillment: expected = ReservationStatus::Confirmed; break;
        case OrderStatus::Shipped:
        case OrderStatus::Delivered: expected = ReservationStatus::Consumed; break;
        case OrderStatus::Cancelled: expected = ReservationStatus::Released; break;
        case OrderStatus::Expired: expected = ReservationStatus::Expired; break;
        }
        if (entry.status() != expected) {
            issues.push_back("Состояние резерва не совпадает с заказом: " + id);
        }
    }
    for (const auto& [id, order] : orders.orders()) {
        if (!reservations_.contains(order->reservationId())) {
            issues.push_back("У заказа отсутствует резерв: " + id);
        }
    }
    return issues;
}
} // namespace shop
