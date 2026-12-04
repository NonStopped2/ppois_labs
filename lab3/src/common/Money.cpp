#include "shop/common/Money.hpp"
#include "shop/common/Validation.hpp"

#include <limits>

// Money хранит целые копейки BYN и проверяет границы арифметики.
// Доли и проценты рассчитываются с целочисленным округлением, важным для скидок и возвратов.
namespace shop {
namespace {
constexpr auto Minimum = std::numeric_limits<std::int64_t>::min();
constexpr auto Maximum = std::numeric_limits<std::int64_t>::max();
constexpr std::int64_t BasisPointScale = 10000;

// Деление в столбик удерживает промежуточные значения в допустимых пределах даже около INT64_MAX.
std::pair<std::uint64_t, std::uint64_t> fraction(std::uint64_t value, std::uint64_t numerator,
                                                 std::uint64_t divisor) {
    std::uint64_t quotient = 0;
    std::uint64_t remainder = 0;
    for (int bit = 62; bit >= 0; --bit) {
        quotient *= 2;
        remainder *= 2;
        if (remainder >= divisor) {
            remainder -= divisor;
            ++quotient;
        }
        if ((value >> bit) & 1U) {
            remainder += numerator;
            if (remainder >= divisor) {
                remainder -= divisor;
                ++quotient;
            }
        }
    }
    return {quotient, remainder};
}
} // namespace

// Создаёт денежное значение из точного количества копеек.
Money::Money(std::int64_t kopecks) noexcept : kopecks_(kopecks) {}

// Возвращает сумму в целых копейках, которую используют денежные вычисления.
std::int64_t Money::kopecks() const noexcept {
    return kopecks_;
}

// Складывает две денежные суммы с проверкой переполнения.
Money Money::checkedAdd(Money other) const {
    const auto right = other.kopecks_;
    detail::require(
        !((right > 0 && kopecks_ > Maximum - right) || (right < 0 && kopecks_ < Minimum - right)),
        "Переполнение денежной суммы");
    return Money(kopecks_ + right);
}

// Вычитает денежную сумму с проверкой переполнения.
Money Money::checkedSubtract(Money other) const {
    const auto right = other.kopecks_;
    detail::require(
        !((right < 0 && kopecks_ > Maximum + right) || (right > 0 && kopecks_ < Minimum + right)),
        "Переполнение денежной разности");
    return Money(kopecks_ - right);
}

// Умножает копейки на количество с проверкой границ результата.
Money Money::multiply(std::int64_t quantity) const {
    detail::require(quantity >= 0, "Количество не может быть отрицательным");
    if (quantity == 0) {
        return Money{};
    }
    detail::require(kopecks_ <= Maximum / quantity && kopecks_ >= Minimum / quantity,
                    "Переполнение стоимости количества");
    return Money(kopecks_ * quantity);
}

// Вычисляет целую часть денежной доли.
Money Money::fractionFloor(std::int64_t numerator, std::int64_t denominator) const {
    return fractionParts(numerator, denominator).first;
}

// Возвращает целую часть и остаток для точного распределения копеек.
std::pair<Money, std::int64_t> Money::fractionParts(std::int64_t numerator,
                                                    std::int64_t denominator) const {
    detail::require(kopecks_ >= 0 && denominator > 0 && numerator >= 0 && numerator <= denominator,
                    "Некорректная доля денежной суммы");
    const auto [quotient, remainder] = fraction(kopecks_, numerator, denominator);
    return {Money(static_cast<std::int64_t>(quotient)), static_cast<std::int64_t>(remainder)};
}

// Переводит базисные пункты в денежную долю.
Money Money::percentageFloor(std::int64_t basisPoints) const {
    return fractionFloor(basisPoints, BasisPointScale);
}

// Форматирует целые копейки как BYN с двумя знаками после точки.
std::string Money::format() const {
    // Модуль INT64_MIN вычисляем без смены знака в знаковом типе, где результат не представим.
    const auto magnitude = kopecks_ < 0 ? std::uint64_t{0} - static_cast<std::uint64_t>(kopecks_)
                                        : static_cast<std::uint64_t>(kopecks_);
    const auto cents = magnitude % 100;
    return (kopecks_ < 0 ? "-" : "") + std::to_string(magnitude / 100) + "." +
           (cents < 10 ? "0" : "") + std::to_string(cents) + " BYN";
}

} // namespace shop
