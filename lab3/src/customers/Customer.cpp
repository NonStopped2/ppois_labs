#include "shop/customers/Customer.hpp"
#include "shop/common/CustomerRestrictedException.hpp"
#include "shop/common/Lookup.hpp"
#include "shop/common/Validation.hpp"

// Customer объединяет ID покупателя, контакты и ограничения аккаунта.
// Checkout обращается к покупателю, чтобы проверить право оформить заказ.
namespace shop {

// Создаёт карточку с контактом и временем регистрации.
Customer::Customer(std::string_view id, ContactDetails contacts, Timestamp registeredAt)
    : id_(detail::text(id, "ID покупателя")), contacts_(std::move(contacts)),
      registeredAt_(registeredAt) {
    detail::require(registeredAt >= 0, "Некорректное время регистрации");
}
// Возвращает идентификатор объекта.
const std::string& Customer::id() const noexcept {
    return id_;
}
// Возвращает контактные данные покупателя.
const ContactDetails& Customer::contacts() const noexcept {
    return contacts_;
}
// Возвращает время регистрации покупателя.
Timestamp Customer::registeredAt() const noexcept {
    return registeredAt_;
}
// Возвращает текущий этап обработки объекта.
CustomerStatus Customer::status() const noexcept {
    return status_;
}
// Возвращает сохранённую причину ограничения покупок.
const std::string& Customer::restrictionReason() const noexcept {
    return restrictionReason_;
}

// Запрещает новые покупки и запоминает причину ограничения.
void Customer::restrictPurchases(std::string_view reason) {
    auto explanation = detail::text(reason, "причина ограничения");
    detail::check<CustomerRestrictedException>(status_ == CustomerStatus::Active,
                                               "Покупки уже ограничены");
    restrictionReason_.swap(explanation);
    status_ = CustomerStatus::Restricted;
}
// Восстанавливает возможность оформлять заказы.
void Customer::restorePurchases() {
    detail::check<CustomerRestrictedException>(status_ == CustomerStatus::Restricted,
                                               "Покупатель не ограничен");
    restrictionReason_.clear();
    status_ = CustomerStatus::Active;
}
// Отклоняет оформление для ограниченного покупателя.
void Customer::assertMayCheckout() const {
    detail::check<CustomerRestrictedException>(status_ == CustomerStatus::Active,
                                               "Новые покупки ограничены: " + restrictionReason_);
}

} // namespace shop
