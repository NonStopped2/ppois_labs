#include "shop/returns/ReturnLine.hpp"
#include "shop/common/Lookup.hpp"
#include "shop/common/ReturnRuleException.hpp"

// ReturnLine описывает SKU, заявленное количество и причину возврата.
// Смещение указывает, с какой единицы строки заказа начинать расчёт после прежних возвратов.
namespace shop {
// Фиксирует выбранный SKU, причину и диапазон возвращаемых единиц.
ReturnLine::ReturnLine(const OrderLine& purchased, std::int64_t requestedQuantity,
                       std::int64_t alreadyReturnedOffset, ReturnReason reason)
    : sku_(purchased.sku()), requestedQuantity_(requestedQuantity),
      alreadyReturnedOffset_(alreadyReturnedOffset), reason_(reason) {
    detail::check<ReturnRuleException>(
        requestedQuantity > 0 && alreadyReturnedOffset >= 0 &&
            alreadyReturnedOffset <= purchased.quantity() &&
            requestedQuantity <= purchased.quantity() - alreadyReturnedOffset &&
            (reason == ReturnReason::ChangedMind || reason == ReturnReason::Defective ||
             reason == ReturnReason::WrongItem),
        "Некорректное возвратное количество, смещение или причина");
    maximumRefund_ =
        purchased.allocation().netForUnitRange(alreadyReturnedOffset, requestedQuantity);
}
// Возвращает артикул конкретного варианта товара.
const std::string& ReturnLine::sku() const noexcept {
    return sku_;
}
// Возвращает число единиц, указанных в заявке.
std::int64_t ReturnLine::requestedQuantity() const noexcept {
    return requestedQuantity_;
}
// Возвращает сколько единиц позиции уже учтено в прежних возвратах.
std::int64_t ReturnLine::alreadyReturnedOffset() const noexcept {
    return alreadyReturnedOffset_;
}
// Возвращает причину, указанную в документе.
ReturnReason ReturnLine::reason() const noexcept {
    return reason_;
}
// Возвращает верхнюю сумму возмещения по заявленным единицам.
Money ReturnLine::maximumRefund() const noexcept {
    return maximumRefund_;
}
} // namespace shop
