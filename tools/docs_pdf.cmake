# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Theannor
#
# Erzeugt aus den Anleitungen in docs/ PDFs (Pandoc mit Typst) in <build>/docs/.
# Ziel docs_pdf läuft bei jedem Build mit, baut aber nur neu, wenn sich eine
# Anleitung, der Link-Filter, das Stylesheet oder die Versionsnummer geändert hat.
# Fehlen pandoc oder typst, gibt es nur eine Meldung; die Firmware wird trotzdem gebaut.
# Erwartet PROJECT_VER (tools/project_version.cmake).

# Anleitungen (ohne .md) und ihre Sprache, gleiche Reihenfolge
set(DOCS_PDF_NAMES     anleitung-wlan user-guide-wifi)
set(DOCS_PDF_LANGS     de             en)
set(DOCS_PDF_SRC_DIR   "${CMAKE_CURRENT_LIST_DIR}/../docs")
set(DOCS_PDF_OUT_DIR   "${CMAKE_BINARY_DIR}/docs")
set(DOCS_PDF_FILTER    "${CMAKE_CURRENT_LIST_DIR}/docs_links_to_pdf.lua")
set(DOCS_PDF_STYLE     "${CMAKE_CURRENT_LIST_DIR}/docs_pdf_style.typ")
set(DOCS_PDF_PAPER     "a4")

find_program(PANDOC_EXECUTABLE pandoc)
find_program(TYPST_EXECUTABLE typst)

if(NOT PANDOC_EXECUTABLE OR NOT TYPST_EXECUTABLE)
    message(STATUS "Anleitungen als PDF: übersprungen (pandoc und typst nötig)")
    return()
endif()

# Versionsnummer als Datei: wird nur bei Änderung neu geschrieben, damit die
# PDFs nicht bei jedem Configure neu entstehen
file(MAKE_DIRECTORY "${DOCS_PDF_OUT_DIR}")
file(CONFIGURE OUTPUT "${DOCS_PDF_OUT_DIR}/version.txt" CONTENT "${PROJECT_VER}\n")

set(_docs_pdf_outputs)
foreach(_name _lang IN ZIP_LISTS DOCS_PDF_NAMES DOCS_PDF_LANGS)
    set(_src "${DOCS_PDF_SRC_DIR}/${_name}.md")
    set(_pdf "${DOCS_PDF_OUT_DIR}/${_name}.pdf")
    add_custom_command(
        OUTPUT "${_pdf}"
        # Erste Überschrift wird zum Titel, Version als Untertitel
        COMMAND "${PANDOC_EXECUTABLE}" "${_src}"
                --from=gfm --to=typst
                --pdf-engine=${TYPST_EXECUTABLE}
                --shift-heading-level-by=-1
                --lua-filter=${DOCS_PDF_FILTER}
                --include-in-header=${DOCS_PDF_STYLE}
                --metadata=lang:${_lang}
                "--metadata=subtitle:Version ${PROJECT_VER}"
                --variable=papersize:${DOCS_PDF_PAPER}
                --output=${_pdf}
        DEPENDS "${_src}" "${DOCS_PDF_FILTER}" "${DOCS_PDF_STYLE}" "${DOCS_PDF_OUT_DIR}/version.txt"
        WORKING_DIRECTORY "${DOCS_PDF_SRC_DIR}"
        COMMENT "Anleitung als PDF: ${_name}.pdf"
        VERBATIM)
    list(APPEND _docs_pdf_outputs "${_pdf}")
endforeach()

add_custom_target(docs_pdf ALL DEPENDS ${_docs_pdf_outputs})
message(STATUS "Anleitungen als PDF: ${DOCS_PDF_OUT_DIR}")
