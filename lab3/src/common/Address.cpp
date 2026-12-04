#include "shop/common/Address.hpp"
#include "shop/common/Validation.hpp"

// Address хранит проверенные адресные данные как значение.
// Расчёт и заказ получают собственный адрес, поэтому правка адресной книги его не меняет.
namespace shop {

// Нормализует адресные поля перед сохранением собственного снимка адреса.
Address::Address(std::string_view country, std::string_view postalCode, std::string_view city,
                 std::string_view street, std::string_view building, std::string_view apartment)
    : country_(detail::text(country, "страна")), postalCode_(detail::text(postalCode, "индекс")),
      city_(detail::text(city, "город")), street_(detail::text(street, "улица")),
      building_(detail::text(building, "дом")),
      apartment_(detail::text(apartment, "квартира", true)) {
    detail::require(country_ == "BY", "Поддерживаются только адреса Беларуси (BY)");
    detail::require(postalCode_.size() == 6 && detail::digits(postalCode_),
                    "Почтовый индекс должен содержать шесть цифр");
}

// Возвращает страну адреса.
const std::string& Address::country() const noexcept {
    return country_;
}
// Возвращает индекс для проверки зоны доставки.
const std::string& Address::postalCode() const noexcept {
    return postalCode_;
}
// Возвращает населённый пункт.
const std::string& Address::city() const noexcept {
    return city_;
}
// Возвращает улицу.
const std::string& Address::street() const noexcept {
    return street_;
}
// Возвращает номер дома.
const std::string& Address::building() const noexcept {
    return building_;
}
// Возвращает номер квартиры, если указан.
const std::string& Address::apartment() const noexcept {
    return apartment_;
}

} // namespace shop
