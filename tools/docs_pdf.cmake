# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Theannor
#
# Erzeugt aus den Anleitungen in docs/ PDFs (Pandoc mit Typst) in <build>/docs/:
#   <name>.pdf          A4
#   <name>-a5.pdf       A5, Seite für Seite
#   <name>-booklet.pdf  Heft: je zwei A5-Seiten auf A4 quer, zum doppelseitigen
#                       Druck (Wenden an der kurzen Kante) und Falten in der Mitte
# Ziel docs_pdf läuft bei jedem Build mit, baut aber nur neu, wenn sich eine
# Anleitung, der Link-Filter, das Stylesheet, die Heft-Dateien oder die
# Versionsnummer geändert haben.
# Fehlen pandoc oder typst, gibt es nur eine Meldung; die Firmware wird trotzdem gebaut.
# Erwartet PROJECT_VER (tools/project_version.cmake).

# Anleitungen (ohne .md) und ihre Sprache, gleiche Reihenfolge
set(DOCS_PDF_NAMES     anleitung user-guide)
set(DOCS_PDF_LANGS     de             en)
set(DOCS_PDF_SRC_DIR   "${CMAKE_CURRENT_LIST_DIR}/../docs")
set(DOCS_PDF_OUT_DIR   "${CMAKE_BINARY_DIR}/docs")
set(DOCS_PDF_FILTER    "${CMAKE_CURRENT_LIST_DIR}/docs_links_to_pdf.lua")
set(DOCS_PDF_STYLE     "${CMAKE_CURRENT_LIST_DIR}/docs_pdf_style.typ")
set(DOCS_PDF_PAPER     "a4")
# Heft (A5 auf A4)
set(DOCS_BOOKLET_META   "${CMAKE_CURRENT_LIST_DIR}/docs_booklet.yaml")
set(DOCS_BOOKLET_PAGES  "${CMAKE_CURRENT_LIST_DIR}/docs_booklet_pages.typ")
set(DOCS_BOOKLET_IMPOSE "${CMAKE_CURRENT_LIST_DIR}/docs_booklet_impose.typ")
set(DOCS_BOOKLET_SCRIPT "${CMAKE_CURRENT_LIST_DIR}/docs_booklet.cmake")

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
# Typst liest nur Dateien unter dem Verzeichnis der Hauptdatei: Ausschießen
# deshalb neben die A5-PDFs kopieren
configure_file("${DOCS_BOOKLET_IMPOSE}" "${DOCS_PDF_OUT_DIR}/booklet_impose.typ" COPYONLY)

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

    # Heft: Pandoc schreibt die A5-Fassung als Typst-Quelle, das Skript
    # übersetzt sie, liest die Seitenzahl und schießt sie auf A4 aus
    set(_a5_typ  "${DOCS_PDF_OUT_DIR}/${_name}-a5.typ")
    set(_a5_pdf  "${DOCS_PDF_OUT_DIR}/${_name}-a5.pdf")
    set(_booklet "${DOCS_PDF_OUT_DIR}/${_name}-booklet.pdf")
    add_custom_command(
        OUTPUT "${_a5_pdf}" "${_booklet}"
        BYPRODUCTS "${_a5_typ}"
        COMMAND "${PANDOC_EXECUTABLE}" "${_src}"
                --from=gfm --to=typst --standalone
                --shift-heading-level-by=-1
                --lua-filter=${DOCS_PDF_FILTER}
                --include-in-header=${DOCS_PDF_STYLE}
                --include-after-body=${DOCS_BOOKLET_PAGES}
                --metadata-file=${DOCS_BOOKLET_META}
                --metadata=lang:${_lang}
                "--metadata=subtitle:Version ${PROJECT_VER}"
                --output=${_a5_typ}
        COMMAND "${CMAKE_COMMAND}"
                "-DTYPST=${TYPST_EXECUTABLE}"
                "-DA5_TYP=${_a5_typ}"
                "-DA5_PDF=${_a5_pdf}"
                "-DIMPOSE_TYP=${DOCS_PDF_OUT_DIR}/booklet_impose.typ"
                "-DBOOKLET_PDF=${_booklet}"
                -P "${DOCS_BOOKLET_SCRIPT}"
        DEPENDS "${_src}" "${DOCS_PDF_FILTER}" "${DOCS_PDF_STYLE}"
                "${DOCS_BOOKLET_META}" "${DOCS_BOOKLET_PAGES}"
                "${DOCS_PDF_OUT_DIR}/booklet_impose.typ" "${DOCS_BOOKLET_SCRIPT}"
                "${DOCS_PDF_OUT_DIR}/version.txt"
        WORKING_DIRECTORY "${DOCS_PDF_SRC_DIR}"
        COMMENT "Anleitung als A5-Heft: ${_name}-booklet.pdf"
        VERBATIM)
    list(APPEND _docs_pdf_outputs "${_a5_pdf}" "${_booklet}")
endforeach()

add_custom_target(docs_pdf ALL DEPENDS ${_docs_pdf_outputs})
message(STATUS "Anleitungen als PDF: ${DOCS_PDF_OUT_DIR}")
