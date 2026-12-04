#include "shop/inventory/StockReservation.hpp"
#include "shop/common/Lookup.hpp"
#include "shop/common/ReservationStateException.hpp"
#include "shop/common/Validation.hpp"

// StockReservation удерживает количества по SKU для одного заказа до установленного срока.
// Подтверждённый при оплате резерв списывается при отправке либо освобождается при отмене.
namespace shop {
// Проверяет сроки и фиксирует количества по SKU за конкретным заказом.
StockReservation::StockReservation(std::string_view id, std::string_view orderId,
                                   std::string_view warehouseId,
                                   std::map<std::string, std::int64_t> quantities,
                                   Timestamp createdAt, Timestamp expiresAt)
    : id_(detail::text(id, "резерв")), orderId_(detail::text(orderId, "заказ")),
      warehouseId_(detail::text(warehouseId, "склад")), quantities_(std::move(quantities)),
      createdAt_(createdAt), expiresAt_(expiresAt), changedAt_(createdAt) {
    detail::require(createdAt >= 0 && expiresAt > createdAt && !quantities_.empty(),
                    "Некорректный резерв");
    for (const auto& [sku, amount] : quantities_) {
        detail::require(detail::text(sku, "SKU") == sku && amount > 0,
                        "Некорректная позиция резерва");
    }
}
// Возвращает идентификатор объекта.
const std::string& StockReservation::id() const noexcept {
    return id_;
}
// Возвращает ID заказа, к которому относится документ.
const std::string& StockReservation::orderId() const noexcept {
    return orderId_;
}
// Возвращает ID склада, на котором учитывается товар.
const std::string& StockReservation::warehouseId() const noexcept {
    return warehouseId_;
}
// Возвращает количества по SKU в документе.
const std::map<std::string, std::int64_t>& StockReservation::quantities() const noexcept {
    return quantities_;
}
// Возвращает учебное время создания записи.
Timestamp StockReservation::createdAt() const noexcept {
    return createdAt_;
}
// Возвращает время истечения резерва.
Timestamp StockReservation::expiresAt() const noexcept {
    return expiresAt_;
}
// Возвращает время последнего изменения.
Timestamp StockReservation::changedAt() const noexcept {
    return changedAt_;
}
// Возвращает текущий этап обработки объекта.
ReservationStatus StockReservation::status() const noexcept {
    return status_;
}
// Проверяет, удерживает ли резерв товар в текущем состоянии.
bool StockReservation::live() const noexcept {
    return status_ == ReservationStatus::Held || status_ == ReservationStatus::Confirmed;
}
// Отклоняет действия задним числом относительно последнего события.
void StockReservation::checkTime(Timestamp now) const {
    detail::check<ReservationStateException>(now >= changedAt_, "Нарушена хронология резерва");
}
// Фиксирует оплату в пределах срока удержания резерва.
void StockReservation::confirm(Timestamp now) {
    checkTime(now);
    detail::check<ReservationStateException>(status_ == ReservationStatus::Held && now < expiresAt_,
                                             "Неоплаченный резерв недоступен");
    status_ = ReservationStatus::Confirmed;
    changedAt_ = now;
}
// Отмечает окончательное списание подтверждённого резерва.
void StockReservation::consume(Timestamp now) {
    checkTime(now);
    detail::check<ReservationStateException>(status_ == ReservationStatus::Confirmed,
                                             "Отгрузка требует оплаченного резерва");
    status_ = ReservationStatus::Consumed;
    changedAt_ = now;
}
// Возвращает удержанные единицы в свободный остаток.
void StockReservation::release(Timestamp now) {
    checkTime(now);
    detail::check<ReservationStateException>(live(), "Резерв уже завершён");
    status_ = ReservationStatus::Released;
    changedAt_ = now;
}
// Снимает истёкший резерв и освобождает его количество.
void StockReservation::expire(Timestamp now) {
    checkTime(now);
    detail::check<ReservationStateException>(status_ == ReservationStatus::Held &&
                                                 now >= expiresAt_,
                                             "Резерв ещё не истёк или уже оплачен");
    status_ = ReservationStatus::Expired;
    changedAt_ = now;
}
// Продлевает срок резерва с проверкой допустимого состояния.
void StockReservation::extend(Timestamp now, Timestamp newDeadline) {
    checkTime(now);
    detail::check<ReservationStateException>(status_ == ReservationStatus::Held &&
                                                 now < expiresAt_ && newDeadline > expiresAt_,
                                             "Нельзя продлить этот резерв");
    expiresAt_ = newDeadline;
    changedAt_ = now;
}
} // namespace shop
