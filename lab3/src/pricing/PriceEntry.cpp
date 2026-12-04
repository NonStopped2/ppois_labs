#include "shop/pricing/PriceEntry.hpp"
#include "shop/common/Validation.hpp"

// PriceEntry связывает цену с конкретным SKU в прайс-листе.
// Время изменения и ревизия относятся к записи цены, а расчёт копирует её денежное значение.
namespace shop {

// Фиксирует цену SKU вместе с временем изменения и ревизией.
PriceEntry::PriceEntry(std::string_view sku, Money unitPrice, Timestamp changedAt,
                       std::int64_t revision)
    : sku_(detail::text(sku, "SKU")), unitPrice_(unitPrice), changedAt_(changedAt),
      revision_(revision) {
    detail::require(unitPrice > Money{} && changedAt >= 0 && revision > 0,
                    "Некорректная запись цены");
}
// Возвращает артикул конкретного варианта товара.
const std::string& PriceEntry::sku() const noexcept {
    return sku_;
}
// Возвращает цену единицы товара.
Money PriceEntry::unitPrice() const noexcept {
    return unitPrice_;
}
// Возвращает время последнего изменения.
Timestamp PriceEntry::changedAt() const noexcept {
    return changedAt_;
}
// Возвращает версию данных для обнаружения изменений.
std::int64_t PriceEntry::revision() const noexcept {
    return revision_;
}

} // namespace shop
