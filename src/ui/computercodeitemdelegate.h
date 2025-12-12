/*
 * Copyright (c) 2025 Danila A. Kondratenko
 *
 * This file is part of K584 Studio.
 *
 * K584 Studio is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * K584 Studio is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with K584 Studio. If not, see <https://www.gnu.org/licenses/>.
 */

#ifndef COMPUTERCODEITEMDELEGATE_H
#define COMPUTERCODEITEMDELEGATE_H

#include <QObject>
#include <QStyledItemDelegate>
#include <QItemDelegate>
#include <QApplication>
#include <QtSvg/QSvgRenderer>

/** \addtogroup ui
 * @{
 */

/**
 * \namespace ComputerCode
 * \brief Пространство имён для ролей данных ComputerCodeModel.
 * @{
 */
namespace ComputerCode {

/**
 * \brief Роль данных ComputerCodeModel.
 */
enum Role {
    CursorState = Qt::UserRole + 1, ///< состояние курсора
    BreakpointState, ///< состояние точки останова
};

}
/** @} */

/**
 * \brief Делегат элементов для программного кода микроЭВМ.
 *
 * Используется вместе с QTreeView и ComputerCodeModel.
 * \see ComputerCodeModel
 */
class ComputerCodeItemDelegate : public QStyledItemDelegate
{
    Q_OBJECT

    /// Отрисовщик иконки курсора.
    QSvgRenderer *m_cursorRenderer;
    /// Отрисовщик иконки точки останова.
    QSvgRenderer *m_breakpointRenderer;
    /// Отрисовщик иконки точки останова с курсором.
    QSvgRenderer *m_cursorAndBreakpointRenderer;
private:
    /**
     * \brief Нарисовать SVG-иконку.
     * \param painter рисователь элемента
     * \param option параметры элемента
     * \param renderer отрисовщик иконки
     */
    void drawSvg(QPainter *painter, const QStyleOptionViewItem& option, QSvgRenderer *renderer) const;

    /**
     * \brief Получить размеры прямоугольника для галочки.
     * 
     * По умолчанию галочка размещается в левой стороне клетки.
     * Данная функция размещает её по центру.
     * \param option параметры элемента
     * \result размеры прямоугольника для галочки
     */
    QRect checkBoxRect(const QStyleOptionViewItem& option) const
    {
        const QWidget *widget = option.widget;
        QStyle *style = widget ? widget->style() : QApplication::style();

        // Get the standard checkbox size
        QStyleOptionButton checkboxStyle;
        QRect checkBoxRect = style->subElementRect(QStyle::SE_CheckBoxIndicator, &checkboxStyle);

        // Center the checkbox in the item's rectangle
        QRect rect = option.rect;
        int x = rect.x() + (rect.width() / 2) - (checkBoxRect.width() / 2);
        int y = rect.y() + (rect.height() / 2) - (checkBoxRect.height() / 2);

        return QRect(x, y, checkBoxRect.width(), checkBoxRect.height());
    }
protected:
    /**
     * \brief Обработчик события редактора.
     * 
     * Вызывается при редактировании элемента, а также при событиях мыши внутри элемента.
     * \param event событие
     * \param model модель данных
     * \param option параметры элемента
     * \param index индекс элемента
     * \result true, если событие обработано, false - если нет
     */
    bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index) override;
public:
    /**
     * Конструктор делегата.
     * \param parent объект-родитель
     */
    explicit ComputerCodeItemDelegate(QObject *parent = nullptr);
    /**
     * \brief Нарисовать элемент.
     * \param painter рисователь элемента
     * \param option параметры элемента
     * \param index индекс элемента
     */
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    /**
     * \brief Определить размер элемента.
     *
     * Метод используется моделью для определения размера ячейки таблицы.
     *
     * \param option параметры элемента
     * \param index индекс элемента
     */
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

/** @} */

#endif // COMPUTERCODEITEMDELEGATE_H
