#include "computercodeitemdelegate.h"

#include <QPainter>
#include <QStyleOptionButton>
#include <QStyleOptionViewItem>
#include <QStyle>
#include <QApplication>
#include <QDebug>
#include <QMouseEvent>

ComputerCodeItemDelegate::ComputerCodeItemDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
{}

void ComputerCodeItemDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    if (index.data(Qt::CheckStateRole).isValid() && !index.data(Qt::DisplayRole).isValid()) {
        qDebug() << index << option;
        QVariant checkState = index.data(Qt::CheckStateRole);

        QStyleOptionViewItem opt = option;
        initStyleOption(&opt, index);
        opt.text.clear();

        const QWidget *widget = option.widget;
        QStyle *style = widget ? widget->style() : QApplication::style();

        QStyleOptionButton checkboxStyle;
        checkboxStyle.state = opt.state;
        checkboxStyle.state |= (index.data(Qt::CheckStateRole).toInt() == Qt::Checked)
                                   ? QStyle::State_On : QStyle::State_Off;
        checkboxStyle.rect = checkBoxRect(opt);

        opt.features &= ~QStyleOptionViewItem::HasDisplay;
        opt.features &= ~QStyleOptionViewItem::HasCheckIndicator;
        style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, widget);
        opt.features |= QStyleOptionViewItem::HasCheckIndicator;
        style->drawPrimitive(QStyle::PE_IndicatorItemViewItemCheck, &checkboxStyle, painter, widget);
    }
    else {
        QStyledItemDelegate::paint(painter, option, index);
    }
}

bool ComputerCodeItemDelegate::editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index)
{
    if (((event->type() == QEvent::MouseButtonRelease)
         ||(event->type() == QEvent::MouseButtonPress)
         ||(event->type() == QEvent::MouseButtonDblClick))
        && index.data(Qt::CheckStateRole).isValid()
        && !index.data(Qt::DisplayRole).isValid()) {

        if ((event->type() == QEvent::MouseButtonPress)
            || (event->type() == QEvent::MouseButtonDblClick))
            return true;

        QMouseEvent* mouseEvent = reinterpret_cast<QMouseEvent*>(event);
        if (checkBoxRect(option).contains(mouseEvent->pos())) {
            // Toggle the check state
            Qt::CheckState currentState = static_cast<Qt::CheckState>(index.data(Qt::CheckStateRole).toInt());
            Qt::CheckState newState = (currentState == Qt::Checked) ? Qt::Unchecked : Qt::Checked;
            return model->setData(index, newState, Qt::CheckStateRole);
        }
        else {
            return false;
        }
    }

    return QStyledItemDelegate::editorEvent(event, model, option, index);
}
