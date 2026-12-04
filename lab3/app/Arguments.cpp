#include "Arguments.hpp"
#include "InputError.hpp"
#include "InputReader.hpp"

// Arguments читает параметры команды по порядку и проверяет их количество.
namespace shop::ui {
Arguments::Arguments(const std::vector<std::string>& tokens) : tokens_(tokens) {}
// Берёт следующий обязательный аргумент и сообщает его имя при отсутствии.
std::string Arguments::take(std::string_view name) {
    if (empty()) {
        throw InputError("Не задан параметр: " + std::string(name));
    }
    return tokens_[position_++];
}
// Читает аргумент как целое число.
std::int64_t Arguments::number(std::string_view name) {
    return InputReader::integer(take(name));
}
// Читает аргумент как yes или no.
bool Arguments::boolean(std::string_view name) {
    return InputReader::yesNo(take(name));
}
// Показывает, остались ли необработанные аргументы.
bool Arguments::empty() const noexcept {
    return position_ >= tokens_.size();
}
// Забирает оставшуюся часть параметров команды.
std::vector<std::string> Arguments::rest() {
    std::vector<std::string> result;
    while (!empty()) {
        result.push_back(take("параметр"));
    }
    return result;
}
// Проверяет, что после разбора осталось ровно ноль параметров.
void Arguments::finish() const {
    if (!empty()) {
        throw InputError("Лишние параметры команды");
    }
}
} // namespace shop::ui
