#include "shop/pricing/Coupon.hpp"
#include "shop/common/Lookup.hpp"
#include "shop/common/PromotionRuleException.hpp"
#include "shop/common/Validation.hpp"

// Coupon связывает код с акцией, сроком и лимитами использования.
// Удержание и подтверждение квот ведёт CouponBook.
namespace shop {

// Приводит пользовательский ввод купона к формату ключа в реестре.
std::string Coupon::normalizeCode(std::string_view code) {
    auto normalized = detail::text(code, "код купона");
    detail::require(normalized.size() <= 64, "Слишком длинный код купона");
    for (auto& ch : normalized) {
        if (ch >= 'a' && ch <= 'z') {
            ch = static_cast<char>(ch - 'a' + 'A');
        }
        detail::require((ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '-',
                        "Код купона содержит только латинские буквы, цифры и дефис");
    }
    return normalized;
}
// Привязывает нормализованный код к акции, сроку и допустимым лимитам.
Coupon::Coupon(std::string_view code, std::string_view promotionId, std::int64_t totalUseLimit,
               std::int64_t perCustomerLimit, TimeWindow window, bool enabled)
    : code_(normalizeCode(code)), promotionId_(detail::text(promotionId, "акция купона")),
      totalUseLimit_(totalUseLimit), perCustomerLimit_(perCustomerLimit), window_(window),
      enabled_(enabled) {
    detail::require(totalUseLimit > 0 && perCustomerLimit > 0 && perCustomerLimit <= totalUseLimit,
                    "Некорректные лимиты купона");
}
// Возвращает нормализованный код купона.
const std::string& Coupon::code() const noexcept {
    return code_;
}
// Возвращает ID акции, к которой привязан код.
const std::string& Coupon::promotionId() const noexcept {
    return promotionId_;
}
// Возвращает общий лимит использований кода.
std::int64_t Coupon::totalUseLimit() const noexcept {
    return totalUseLimit_;
}
// Возвращает лимит использований для одного покупателя.
std::int64_t Coupon::perCustomerLimit() const noexcept {
    return perCustomerLimit_;
}
// Возвращает период действия скидки или купона.
const TimeWindow& Coupon::window() const noexcept {
    return window_;
}
// Возвращает признак доступности правила.
bool Coupon::enabled() const noexcept {
    return enabled_;
}
// Проверяет, доступен ли код покупателю в заданный момент.
void Coupon::assertRedeemable(const Customer& customer, std::int64_t totalUsed,
                              std::int64_t customerUsed, Timestamp now) const {
    customer.assertMayCheckout();
    detail::check<PromotionRuleException>(enabled_ && window_.contains(now) && totalUsed >= 0 &&
                                              customerUsed >= 0 && customerUsed <= totalUsed &&
                                              totalUsed < totalUseLimit_ &&
                                              customerUsed < perCustomerLimit_,
                                          "Купон отключён, истёк или исчерпан");
}

} // namespace shop
