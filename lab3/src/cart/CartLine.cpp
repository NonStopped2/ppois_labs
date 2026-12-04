#include "shop/cart/CartLine.hpp"
#include "shop/common/Validation.hpp"
// CartLine связывает SKU с количеством и временем добавления.
// Фиксированные условия покупки появляются позже, в строке расчёта и заказа.
namespace shop {
// Проверяет артикул, положительное количество и время добавления.
CartLine::CartLine(std::string_view sku, std::int64_t quantity, Timestamp addedAt)
    : sku_(detail::text(sku, "SKU")), quantity_(quantity), addedAt_(addedAt) {
    detail::require(quantity > 0 && addedAt >= 0, "Некорректная строка корзины");
}
// Возвращает артикул конкретного варианта товара.
const std::string& CartLine::sku() const noexcept {
    return sku_;
}
// Возвращает число единиц в позиции.
std::int64_t CartLine::quantity() const noexcept {
    return quantity_;
}
// Возвращает учебное время первого добавления позиции.
Timestamp CartLine::addedAt() const noexcept {
    return addedAt_;
}
} // namespace shop
