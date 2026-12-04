#include "shop/common/TimeWindow.hpp"
#include "shop/common/Validation.hpp"

// TimeWindow задаёт полуинтервал времени: начало входит, конец исключается.
// Его используют акции и отчёты, чтобы одинаково обрабатывать границы периодов.
namespace shop {

// Проверяет границы полуинтервала перед сравнением временных отметок.
TimeWindow::TimeWindow(Timestamp startsAt, Timestamp endsAt)
    : startsAt_(startsAt), endsAt_(endsAt) {
    detail::require(startsAt >= 0 && endsAt > startsAt, "Некорректный интервал времени");
}

// Возвращает включённую левую границу периода.
Timestamp TimeWindow::startsAt() const noexcept {
    return startsAt_;
}
// Возвращает исключённую правую границу периода.
Timestamp TimeWindow::endsAt() const noexcept {
    return endsAt_;
}
// Проверяет попадание момента в полуинтервал.
bool TimeWindow::contains(Timestamp time) const noexcept {
    return time >= startsAt_ && time < endsAt_;
}
// Проверяет пересечение полуинтервалов без общей исключённой границы.
bool TimeWindow::overlaps(const TimeWindow& other) const noexcept {
    return startsAt_ < other.endsAt_ && other.startsAt_ < endsAt_;
}

} // namespace shop
