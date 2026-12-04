#include "shop/inventory/ReceiptLine.hpp"
#include "shop/common/Validation.hpp"
// ReceiptLine описывает позицию прихода: SKU, количество, закупочную цену и партию.
// StockReceipt собирает позиции, по которым Inventory увеличивает физический остаток.
namespace shop {
// Фиксирует количество, закупочную цену и партию позиции прихода.
ReceiptLine::ReceiptLine(std::string_view sku, std::int64_t quantity, Money purchaseUnitCost,
                         std::string_view batchReference)
    : sku_(detail::text(sku, "SKU")), quantity_(quantity), purchaseUnitCost_(purchaseUnitCost),
      batchReference_(detail::text(batchReference, "партия")) {
    detail::require(quantity > 0 && purchaseUnitCost >= Money{}, "Некорректная строка поставки");
    total();
}
// Возвращает артикул конкретного варианта товара.
const std::string& ReceiptLine::sku() const noexcept {
    return sku_;
}
// Возвращает число единиц в позиции.
std::int64_t ReceiptLine::quantity() const noexcept {
    return quantity_;
}
// Возвращает закупочную стоимость единицы.
Money ReceiptLine::purchaseUnitCost() const noexcept {
    return purchaseUnitCost_;
}
// Возвращает ссылку на партию поставщика.
const std::string& ReceiptLine::batchReference() const noexcept {
    return batchReference_;
}
// Вычисляет закупочную стоимость всей позиции по цене и количеству.
Money ReceiptLine::total() const {
    return purchaseUnitCost_.multiply(quantity_);
}
} // namespace shop
