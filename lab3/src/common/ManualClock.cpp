#include "shop/common/ManualClock.hpp"
#include "shop/common/Validation.hpp"

// ManualClock задаёт учебное время, которым управляет CLI и которое сохраняется в JSON.
// По этим часам магазин проверяет сроки оплаты, возврата и действия предложений.
namespace shop {

// Устанавливает исходное учебное время.
ManualClock::ManualClock(Timestamp initial) : now_(initial) {
    detail::require(initial >= 0, "Учебное время не может быть отрицательным");
}

// Возвращает текущую отметку учебных часов.
Timestamp ManualClock::now() const noexcept {
    return now_;
}
// Переводит учебные часы вперёд с проверкой границ времени.
void ManualClock::advance(std::int64_t seconds) {
    now_ = detail::addNonnegative(now_, seconds);
}

} // namespace shop
