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

#include "computercodeitemdelegate.h"

#include <QPainter>
#include <QStyleOptionButton>
#include <QStyleOptionViewItem>
#include <QStyle>
#include <QApplication>
#include <QDebug>
#include <QMouseEvent>
#include <QtSvg/QSvgRenderer>

ComputerCodeItemDelegate::ComputerCodeItemDelegate(QObject *parent)
    : QStyledItemDelegate(parent)
    , m_cursorRenderer(new QSvgRenderer(QString(":/leftside/cursor.svg"), this))
    , m_breakpointRenderer(new QSvgRenderer(QString(":/leftside/breakpoint.svg"), this))
    , m_cursorAndBreakpointRenderer(new QSvgRenderer(QString(":/leftside/cursor_and_breakpoint.svg"), this))
{}

void ComputerCodeItemDelegate::paint(QPainter *painter, const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    if (index.data(Qt::CheckStateRole).isValid() && !index.data(Qt::DisplayRole).isValid()) {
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
    else if (index.data(ComputerCode::CursorState).isValid() && index.data(ComputerCode::BreakpointState).isValid()) {
        QStyleOptionViewItem opt = option;
        initStyleOption(&opt, index);
        opt.text.clear();

        const QWidget *widget = option.widget;
        QStyle *style = widget ? widget->style() : QApplication::style();
        style->drawControl(QStyle::CE_ItemViewItem, &opt, painter, widget);

        int leftSideState = (index.data(ComputerCode::CursorState).toBool()?1:0) | (index.data(ComputerCode::BreakpointState).toBool()?2:0);
        switch (leftSideState) {
        case 1: // cursor
            drawSvg(painter, option, m_cursorRenderer);
            break;
        case 2:
            drawSvg(painter, option, m_breakpointRenderer);
            break;
        case 3:
            drawSvg(painter, option, m_cursorAndBreakpointRenderer);
            break;
        }
    }
    else {
        QStyledItemDelegate::paint(painter, option, index);
    }
}

bool ComputerCodeItemDelegate::editorEvent(QEvent *event, QAbstractItemModel *model, const QStyleOptionViewItem &option, const QModelIndex &index)
{
    if (((event->type() == QEvent::MouseButtonRelease)
         ||(event->type() == QEvent::MouseButtonPress)
         ||(event->type() == QEvent::MouseButtonDblClick))) {


        if (index.data(Qt::CheckStateRole).isValid()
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
        else if (index.data(ComputerCode::BreakpointState).isValid()) {
            if ((event->type() == QEvent::MouseButtonPress)
                || (event->type() == QEvent::MouseButtonDblClick))
                return true;

            QMouseEvent* mouseEvent = reinterpret_cast<QMouseEvent*>(event);
            bool value = index.data(ComputerCode::BreakpointState).toBool();
            value = !value;
            return model->setData(index, value, ComputerCode::BreakpointState);
        }
    }

    return QStyledItemDelegate::editorEvent(event, model, option, index);
}

void ComputerCodeItemDelegate::drawSvg(QPainter *painter,const QStyleOptionViewItem &option, QSvgRenderer *renderer) const
{
    // Calculate the drawing rectangle (centered in the cell)
    QRect rect = option.rect;
    QSize svgDefaultSize = renderer->defaultSize();

    QRect svgRect(rect.center().x() - svgDefaultSize.width()/2,
                  rect.center().y() - svgDefaultSize.height()/2,
                  svgDefaultSize.width(), svgDefaultSize.height());

    // Draw the SVG
    renderer->render(painter, svgRect);
}

QSize ComputerCodeItemDelegate::sizeHint(const QStyleOptionViewItem &option, const QModelIndex &index) const
{
    QSize leftSideSize = m_cursorAndBreakpointRenderer->defaultSize();
    if (index.data(ComputerCode::CursorState).isValid() && index.data(ComputerCode::BreakpointState).isValid()) {
        leftSideSize.setWidth(leftSideSize.width() + 4);
        return leftSideSize;
    }

    QSize sizeHint = QStyledItemDelegate::sizeHint(option, index);
    sizeHint.setHeight(qMax(leftSideSize.height(), sizeHint.height()));

    return sizeHint;
}
