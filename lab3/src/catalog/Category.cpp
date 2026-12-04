#include "shop/catalog/Category.hpp"
#include "shop/common/Validation.hpp"

// Category задаёт узел дерева каталога и хранит ID родителя.
// Перенос и архивацию согласует ProductCatalog, у которого есть всё дерево.
namespace shop {

// Проверяет данные узла; положение в дереве позже проверяет каталог.
Category::Category(std::string_view id, std::string_view name, std::optional<std::string> parentId)
    : id_(detail::text(id, "ID категории")), name_(detail::text(name, "категория")),
      parentId_(std::move(parentId)) {
    if (parentId_) {
        *parentId_ = detail::text(*parentId_, "родительская категория");
        detail::require(*parentId_ != id_, "Категория не может быть своим родителем");
    }
}
// Возвращает идентификатор объекта.
const std::string& Category::id() const noexcept {
    return id_;
}
// Возвращает название для отображения.
const std::string& Category::name() const noexcept {
    return name_;
}
// Возвращает ID родителя или пустое значение у корня дерева.
const std::optional<std::string>& Category::parentId() const noexcept {
    return parentId_;
}
// Возвращает признак архивной категории.
bool Category::archived() const noexcept {
    return archived_;
}

} // namespace shop
