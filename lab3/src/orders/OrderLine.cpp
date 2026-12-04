#include "shop/orders/OrderLine.hpp"

// OrderLine сохраняет товарные условия строки на момент покупки.
// Возмещение опирается на этот снимок после скидки, даже если цена в каталоге изменилась.
namespace shop {
// Фиксирует коммерческие условия товарной позиции из расчёта.
OrderLine::OrderLine(const QuoteLine& line)
    : sku_(line.sku()), title_(line.title()), quantity_(line.quantity()),
      unitPrice_(line.unitPrice()), allocation_(line.allocation()), netTotal_(line.netTotal()),
      weightGrams_(line.packageSnapshot().weightGrams),
      attributesSnapshot_(line.packageSnapshot().attributes),
      dimensionsMm_(line.packageSnapshot().dimensionsMm), returnEligible_(line.returnEligible()) {}
// Возвращает артикул конкретного варианта товара.
const std::string& OrderLine::sku() const noexcept {
    return sku_;
}
// Возвращает название товара из текущей записи.
const std::string& OrderLine::title() const noexcept {
    return title_;
}
// Возвращает число единиц в позиции.
std::int64_t OrderLine::quantity() const noexcept {
    return quantity_;
}
// Возвращает цену единицы товара.
Money OrderLine::unitPrice() const noexcept {
    return unitPrice_;
}
// Возвращает разбивку скидки для расчёта возврата по единицам.
const DiscountAllocation& OrderLine::allocation() const noexcept {
    return allocation_;
}
// Возвращает сумму строки после скидки.
Money OrderLine::netTotal() const noexcept {
    return netTotal_;
}
// Возвращает массу упаковки в граммах.
std::int64_t OrderLine::weightGrams() const noexcept {
    return weightGrams_;
}
// Возвращает характеристики на момент покупки.
const std::map<std::string, std::string>& OrderLine::attributesSnapshot() const noexcept {
    return attributesSnapshot_;
}
// Возвращает габариты упаковки в миллиметрах.
const std::array<std::int64_t, 3>& OrderLine::dimensionsMm() const noexcept {
    return dimensionsMm_;
}
// Возвращает признак, допускает ли сохранённое правило возврат этой позиции.
bool OrderLine::returnEligible() const noexcept {
    return returnEligible_;
}
// Представляет сохранённую позицию в формате строки расчёта.
QuoteLine OrderLine::asQuoteLine() const {
    const ProductVariant variant(sku_, title_, attributesSnapshot_, weightGrams_, dimensionsMm_);
    return QuoteLine(variant, title_, quantity_, unitPrice_, allocation_.discountTotal(),
                     returnEligible_);
}
} // namespace shop
