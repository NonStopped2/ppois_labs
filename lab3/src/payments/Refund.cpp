#include "shop/payments/Refund.hpp"
#include "shop/common/Validation.hpp"
// Refund фиксирует возмещение по исходному платежу и основание возврата.
// По этим связям можно сверить деньги с заказом и заявкой.
namespace shop {
// Фиксирует основание, сумму и исходный платёж для возмещения.
Refund::Refund(std::string_view id, std::string_view operationId, std::string_view paymentId,
               std::string_view orderId, std::optional<std::string> returnRequestId, Money amount,
               Timestamp createdAt)
    : id_(detail::text(id, "возврат денег")),
      operationId_(detail::text(operationId, "операция возврата денег")),
      paymentId_(detail::text(paymentId, "платёж")), orderId_(detail::text(orderId, "заказ")),
      returnRequestId_(std::move(returnRequestId)), amount_(amount), createdAt_(createdAt) {
    detail::require(amount > Money{} && createdAt >= 0, "Некорректный документ возврата денег");
    if (returnRequestId_) {
        *returnRequestId_ = detail::text(*returnRequestId_, "заявка возврата");
    }
}
// Возвращает идентификатор объекта.
const std::string& Refund::id() const noexcept {
    return id_;
}
// Возвращает ключ операции для связи с журналом повторов.
const std::string& Refund::operationId() const noexcept {
    return operationId_;
}
// Возвращает ID исходного платежа.
const std::string& Refund::paymentId() const noexcept {
    return paymentId_;
}
// Возвращает ID заказа, к которому относится документ.
const std::string& Refund::orderId() const noexcept {
    return orderId_;
}
// Возвращает ID заявки при товарном возврате или пустое значение при отмене заказа.
const std::optional<std::string>& Refund::returnRequestId() const noexcept {
    return returnRequestId_;
}
// Возвращает денежную сумму операции.
Money Refund::amount() const noexcept {
    return amount_;
}
// Возвращает учебное время создания записи.
Timestamp Refund::createdAt() const noexcept {
    return createdAt_;
}
} // namespace shop
