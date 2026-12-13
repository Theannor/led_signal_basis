# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Theannor
#
# Skript (cmake -P), aufgerufen von docs_pdf.cmake: macht aus der A5-Fassung
# einer Anleitung (Typst-Quelle von Pandoc) die A5-PDF und das Heft auf A4.
# Erwartet: TYPST, A5_TYP, A5_PDF, IMPOSE_TYP, BOOKLET_PDF
# (A5_TYP, A5_PDF und IMPOSE_TYP im selben Verzeichnis, das ist Typsts Wurzel).

foreach(_var TYPST A5_TYP A5_PDF IMPOSE_TYP BOOKLET_PDF)
    if(NOT DEFINED ${_var})
        message(FATAL_ERROR "docs_booklet.cmake: ${_var} fehlt")
    endif()
endforeach()

execute_process(
    COMMAND "${TYPST}" compile "${A5_TYP}" "${A5_PDF}"
    RESULT_VARIABLE _rc)
if(NOT _rc EQUAL 0)
    message(FATAL_ERROR "typst compile ${A5_TYP} fehlgeschlagen")
endif()

# Seitenzahl aus dem Metadatum <docs-pages> (docs_booklet_pages.typ)
execute_process(
    COMMAND "${TYPST}" eval "query(<docs-pages>).first().value" --in "${A5_TYP}"
    OUTPUT_VARIABLE _pages
    OUTPUT_STRIP_TRAILING_WHITESPACE
    RESULT_VARIABLE _rc)
if(NOT _rc EQUAL 0 OR NOT _pages MATCHES "^[0-9]+$")
    message(FATAL_ERROR "Seitenzahl von ${A5_TYP} nicht lesbar: '${_pages}'")
endif()

get_filename_component(_a5_name "${A5_PDF}" NAME)
execute_process(
    COMMAND "${TYPST}" compile
            --input "src=${_a5_name}" --input "pages=${_pages}"
            "${IMPOSE_TYP}" "${BOOKLET_PDF}"
    RESULT_VARIABLE _rc)
if(NOT _rc EQUAL 0)
    message(FATAL_ERROR "typst compile ${IMPOSE_TYP} fehlgeschlagen")
endif()
