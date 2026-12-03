-- SPDX-License-Identifier: GPL-3.0-or-later
-- Copyright (C) 2026 Theannor
--
-- Pandoc-Filter: Links auf andere Anleitungen (x.md, x.md#anker) zeigen im PDF
-- auf x.pdf, damit sie neben den PDFs funktionieren. Externe Links bleiben.
function Link(el)
    if not el.target:match("^%a[%w+.-]*:") then
        el.target = el.target:gsub("%.md$", ".pdf"):gsub("%.md#", ".pdf#")
    end
    return el
end
