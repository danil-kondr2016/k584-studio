/*
 * Copyright (c) 2026 Danila A. Kondratenko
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

#include "k584wordexporter.h"

#include <minidocx.hpp>

using namespace docx;

K584WordExporter::K584WordExporter(ReadOnlyMemory *rom, FullMicrocodeWordDecoder *decoder)
    : m_ROM(rom)
    , m_Decoder(decoder)
{}

bool K584WordExporter::saveInto(const std::filesystem::path &outputPath, const std::string &fileTitle)
{
    Document docx;

    auto section = docx.FirstSection();
    section.SetPageSize(MM2Twip(210), MM2Twip(297));
    section.SetPageOrient(Section::Orientation::Landscape);

    // Заголовок
    auto pTitle = docx.AppendParagraph();
    pTitle.SetAlignment(Paragraph::Alignment::Centered);
    auto titleText = std::string("K584 Studio — ") + fileTitle;
    pTitle.AppendRun(titleText);
    pTitle.SetFontStyle(Run::Bold);

    // Таблица
    int columnCount = 2 + m_Decoder->subfieldCount();
    int rowCount = 1025;

    const auto defaultInstruction = m_Decoder->defaultValue();
    while (rowCount > 1) {
        const auto microcode = m_ROM->microcodeWord(rowCount - 2);
        if (microcode != defaultInstruction)
            break;
        if (m_ROM->breakpoint(rowCount - 2))
            break;
        if (!m_ROM->comment(rowCount - 2).empty())
            break;

        rowCount--;
    }

    auto table = docx.AppendTable(rowCount, columnCount);
    table.SetWidthAuto();
    // Заголовок таблицы
    auto cellAddress = table.GetCell(0, 0);
    auto cellAddressPara = cellAddress.FirstParagraph();
    auto cellAddressRun = cellAddressPara.AppendRun("Адрес");
    cellAddressRun.SetFontStyle(Run::Bold);
    cellAddressPara.SetAlignment(Paragraph::Alignment::Centered);
    auto cellComment = table.GetCell(0, columnCount - 1);
    auto cellCommentPara = cellComment.FirstParagraph();
    auto cellCommentRun = cellCommentPara.AppendRun("Комментарий");
    cellCommentRun.SetFontStyle(Run::Bold);
    cellCommentPara.SetAlignment(Paragraph::Alignment::Centered);
    for (int i = 1; i < columnCount - 1; i++) {
        auto cell = table.GetCell(0, i);
        auto title = m_Decoder->subfieldTitle(i - 1);
        auto para = cell.FirstParagraph();
        auto run = para.AppendRun(title);
        para.SetAlignment(Paragraph::Alignment::Centered);
        run.SetFontStyle(Run::Bold);
    }

    for (int i = 0; i < N_INSTRUCTIONS; i++) {
        char addressRepr[8] = {0};
        //snprintf(addressRepr, 8, "%03X", i);
        snprintf(addressRepr, 8, "%03d", i);

        auto cellAddress = table.GetCell(i + 1, 0);
        auto cellAddressPara = cellAddress.FirstParagraph();
        cellAddressPara.SetAlignment(Paragraph::Alignment::Centered);
        auto cellAddressRun = cellAddressPara.AppendRun(addressRepr);
        if (m_ROM->breakpoint(i))
            cellAddressRun.SetFontStyle(Run::Underline);

        auto commentRepr = m_ROM->comment(i);
        auto cellComment = table.GetCell(i + 1, columnCount - 1);
        auto cellCommentPara = cellComment.FirstParagraph();
        cellCommentPara.AppendRun(commentRepr);

        for (int j = 1; j < columnCount - 1; j++) {
            auto subfieldCell = table.GetCell(i + 1, j);
            auto subfieldCellPara = subfieldCell.FirstParagraph();

            int pos = j - 1;
            auto subfield = m_Decoder->subfieldAt(pos);
            ObjID device = subfield.objectId;
            int subDevice = subfield.subfield;
            CodeWord value = m_ROM->opcode(i, m_Decoder, device, subDevice);

            auto field = m_Decoder->field(device).lock();
            auto subfieldRepr = field->fieldRepresentation(subDevice, value);

            subfieldCellPara.AppendRun(subfieldRepr);
        }
    }

    std::u8string u8path = outputPath.generic_u8string();
    std::string u8rawpath((char *)u8path.data(), u8path.size());
    return docx.Save(u8rawpath);
}
