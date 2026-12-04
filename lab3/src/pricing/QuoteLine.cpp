#include "shop/pricing/QuoteLine.hpp"
#include "shop/common/Validation.hpp"

// QuoteLine хранит рассчитанную товарную строку с количеством, ценой и скидкой.
// При оформлении эти условия превращаются в снимок OrderLine.
namespace shop {

// Фиксирует цену, количество и параметры товара для расчёта.
QuoteLine::QuoteLine(const ProductVariant& variant, std::string_view title, std::int64_t quantity,
                     Money unitPrice, Money discount, bool returnEligible)
    : sku_(variant.sku()), title_(detail::text(title, "название позиции")), quantity_(quantity),
      unitPrice_(unitPrice), allocation_(sku_, quantity, unitPrice.multiply(quantity), discount),
      netTotal_(allocation_.netTotal()),
      packageSnapshot_{variant.weightGrams(), variant.dimensionsMm(), variant.attributes()},
      returnEligible_(returnEligible) {
    detail::require(unitPrice > Money{}, "Цена единицы должна быть положительной");
}
// Возвращает артикул конкретного варианта товара.
const std::string& QuoteLine::sku() const noexcept {
    return sku_;
}
// Возвращает название товара из текущей записи.
const std::string& QuoteLine::title() const noexcept {
    return title_;
}
// Возвращает число единиц в позиции.
std::int64_t QuoteLine::quantity() const noexcept {
    return quantity_;
}
// Возвращает цену единицы товара.
Money QuoteLine::unitPrice() const noexcept {
    return unitPrice_;
}
// Возвращает разбивку скидки для расчёта возврата по единицам.
const DiscountAllocation& QuoteLine::allocation() const noexcept {
    return allocation_;
}
// Возвращает сумму строки после скидки.
Money QuoteLine::netTotal() const noexcept {
    return netTotal_;
}
// Возвращает параметры упаковки, зафиксированные при расчёте.
const PackageSnapshot& QuoteLine::packageSnapshot() const noexcept {
    return packageSnapshot_;
}
// Возвращает признак, допускает ли сохранённое правило возврат этой позиции.
bool QuoteLine::returnEligible() const noexcept {
    return returnEligible_;
}

// Строит новую строку расчёта с переданной скидкой.
QuoteLine QuoteLine::withDiscount(Money amount) const {
    auto candidate = *this;
    candidate.allocation_ =
        DiscountAllocation(sku_, quantity_, unitPrice_.multiply(quantity_), amount);
    candidate.netTotal_ = candidate.allocation_.netTotal();
    return candidate;
}

} // namespace shop
