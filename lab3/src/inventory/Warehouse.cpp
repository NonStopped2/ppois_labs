#include "shop/inventory/Warehouse.hpp"
#include "shop/common/Validation.hpp"

// Warehouse задаёт идентичность склада, к которому привязаны резервы и комплектация.
// Inventory учитывает доступность приёма при проведении нового прихода.
namespace shop {
// Создаёт запись склада с ID и адресом.
Warehouse::Warehouse(std::string_view id, std::string_view name, Address address,
                     bool acceptingReceipts)
    : id_(detail::text(id, "склад")), name_(detail::text(name, "название склада")),
      address_(std::move(address)), acceptingReceipts_(acceptingReceipts) {}
// Возвращает идентификатор объекта.
const std::string& Warehouse::id() const noexcept {
    return id_;
}
// Возвращает название для отображения.
const std::string& Warehouse::name() const noexcept {
    return name_;
}
// Ищет адрес по метке, включая выбор адреса по умолчанию при пустой метке.
const Address& Warehouse::address() const noexcept {
    return address_;
}
// Возвращает разрешение на проведение поставок.
bool Warehouse::acceptingReceipts() const noexcept {
    return acceptingReceipts_;
}
// Включает или отключает приём новых поставок складом.
void Warehouse::setAcceptingReceipts(bool enabled) noexcept {
    acceptingReceipts_ = enabled;
}
// Отклоняет поставку, если склад временно её не принимает.
void Warehouse::assertMayReceive() const {
    detail::require(acceptingReceipts_, "Склад не принимает поставки");
}
} // namespace shop
