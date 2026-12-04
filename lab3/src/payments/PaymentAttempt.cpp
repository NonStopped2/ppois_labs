#include "shop/payments/PaymentAttempt.hpp"
#include "shop/common/Lookup.hpp"
#include "shop/common/PaymentRuleException.hpp"
#include "shop/common/Validation.hpp"

// PaymentAttempt хранит результат попытки, включая учебный отказ.
// У успешной попытки есть ссылка на созданный платёж.
namespace shop {
// Создаёт попытку с суммой и способом оплаты до фиксации исхода.
PaymentAttempt::PaymentAttempt(std::string_view id, std::string_view orderId, Money amount,
                               PaymentMethod method, Timestamp createdAt)
    : id_(detail::text(id, "попытка оплаты")), orderId_(detail::text(orderId, "заказ оплаты")),
      amount_(amount), method_(method), createdAt_(createdAt) {
    detail::require(
        amount > Money{} && createdAt >= 0 &&
            (method == PaymentMethod::SimulatedCard || method == PaymentMethod::SimulatedTransfer),
        "Некорректная попытка оплаты");
}
// Возвращает идентификатор объекта.
const std::string& PaymentAttempt::id() const noexcept {
    return id_;
}
// Возвращает ID заказа, к которому относится документ.
const std::string& PaymentAttempt::orderId() const noexcept {
    return orderId_;
}
// Возвращает денежную сумму операции.
Money PaymentAttempt::amount() const noexcept {
    return amount_;
}
// Возвращает выбранный способ оплаты.
PaymentMethod PaymentAttempt::method() const noexcept {
    return method_;
}
// Возвращает учебное время создания записи.
Timestamp PaymentAttempt::createdAt() const noexcept {
    return createdAt_;
}
// Возвращает текущий этап обработки объекта.
AttemptStatus PaymentAttempt::status() const noexcept {
    return status_;
}
// Возвращает причину отказа, если попытка завершилась отказом.
const std::string& PaymentAttempt::failureReason() const noexcept {
    return failureReason_;
}
// Фиксирует успешный исход незавершённой попытки.
void PaymentAttempt::succeed() {
    detail::check<PaymentRuleException>(status_ == AttemptStatus::Pending,
                                        "Попытка оплаты уже завершена");
    status_ = AttemptStatus::Succeeded;
}
// Фиксирует отказ попытки вместе с причиной.
void PaymentAttempt::decline(std::string_view reason) {
    auto explanation = detail::text(reason, "причина отказа оплаты");
    detail::check<PaymentRuleException>(status_ == AttemptStatus::Pending,
                                        "Попытка оплаты уже завершена");
    failureReason_.swap(explanation);
    status_ = AttemptStatus::Declined;
}
} // namespace shop
