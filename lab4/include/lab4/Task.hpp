#pragma once

#include <string>
#include <utility>

namespace lab4 {

/// Task хранит имя задачи и независимый от него приоритет.
/// Две задачи могут иметь равный приоритет и разные имена.
/// Демо показывает устойчивость по сохранению исходного порядка таких задач.
class Task {
  public:
    // Сохраняет имя задачи и ключ для сравнения по приоритету.
    Task(std::string name, int priority) : name_(std::move(name)), priority_(priority) {}

    // Возвращает имя задачи для вывода до и после сортировки.
    const std::string& name() const noexcept {
        return name_;
    }

    // Возвращает ключ сравнения в демонстрации.
    int priority() const noexcept {
        return priority_;
    }

    // Сравнивает оба поля при проверке результата.
    bool operator==(const Task&) const = default;

  private:
    std::string name_;
    int priority_;
};

} // namespace lab4
