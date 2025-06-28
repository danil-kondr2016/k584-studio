#ifndef COMPUTERCODEITEMDELEGATE_H
#define COMPUTERCODEITEMDELEGATE_H

#include <QObject>
#include <QStyledItemDelegate>
#include <QItemDelegate>
#include <QApplication>
#include <QtSvg/QSvgRenderer>

namespace ComputerCode {

enum Role {
    CursorState = Qt::UserRole + 1,
    BreakpointState,
};

}

class ComputerCodeItemDelegate : public QStyledItemDelegate
{
    Q_OBJECT

    QSvgRenderer *m_cursorRenderer, *m_breakpointRenderer, *m_cursorAndBreakpointRenderer;
private:
    void drawSvg(QPainter *painter, const QStyleOptionViewItem& option, QSvgRenderer *renderer) const;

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
    bool editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index);
public:
    explicit ComputerCodeItemDelegate(QObject *parent = nullptr);
    void paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const override;
    QSize sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const override;
};

#endif // COMPUTERCODEITEMDELEGATE_H
