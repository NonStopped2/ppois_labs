#include "shop/common/ContactDetails.hpp"
#include "shop/common/Validation.hpp"

// ContactDetails проверяет и нормализует контакты покупателя.
// Customer хранит карточку целиком; формат телефона приводится к одному виду при создании.
namespace shop {
namespace {
// Убирает разделители и проверяет число цифр, сохраняя ведущий плюс.
std::string normalizePhone(const std::string& value) {
    std::string result;
    for (const char ch : value) {
        if (ch != ' ' && ch != '-' && ch != '(' && ch != ')') {
            result += ch;
        }
    }
    const auto digits =
        result.starts_with('+') ? std::string_view(result).substr(1) : std::string_view(result);
    detail::require(digits.size() >= 7 && digits.size() <= 15 && detail::digits(digits),
                    "Некорректный номер телефона");
    return result;
}
} // namespace

// Проверяет контактные поля и приводит телефон к единому виду.
ContactDetails::ContactDetails(std::string_view fullName, std::string_view email,
                               std::string_view phone)
    : fullName_(detail::text(fullName, "имя")), email_(detail::text(email, "email")),
      phone_(normalizePhone(detail::text(phone, "телефон"))) {
    const auto at = email_.find('@');
    detail::require(at != std::string::npos && at > 0 && at + 1 < email_.size() &&
                        email_.find('@', at + 1) == std::string::npos &&
                        email_.find(' ') == std::string::npos,
                    "Некорректный email");
}

// Возвращает имя из контактной карточки.
const std::string& ContactDetails::fullName() const noexcept {
    return fullName_;
}
// Возвращает почту в сохранённой контактной карточке.
const std::string& ContactDetails::email() const noexcept {
    return email_;
}
// Возвращает нормализованный телефон.
const std::string& ContactDetails::phone() const noexcept {
    return phone_;
}

} // namespace shop
