// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Theannor
//
// Ordnet die Seiten einer A5-PDF als Heft auf A4 quer an: je A4-Seite zwei
// A5-Seiten. Doppelseitig drucken (Wenden an der kurzen Kante), Blätter in
// Reihenfolge aufeinanderlegen, in der Mitte falten.
// Eingaben: --input src=<A5-PDF> --input pages=<Seitenzahl>
// Fehlende Seiten bis zum nächsten Vielfachen von 4 bleiben am Ende leer.
#let src = sys.inputs.at("src")
#let n = int(sys.inputs.at("pages"))
#let sheets = int(calc.ceil(n / 4))
#let total = sheets * 4

#set page(paper: "a4", flipped: true, margin: 0pt)

#let pg(i) = if i <= n { image(src, page: i, width: 100%, height: 100%) } else { [] }
#let side(left, right) = grid(columns: (1fr, 1fr), rows: 100%, pg(left), pg(right))

// Blatt s: vorne letzte|erste, hinten zweite|vorletzte Seite (von außen nach innen)
#for s in range(sheets) {
  if s > 0 { pagebreak() }
  side(total - 2 * s, 2 * s + 1)
  pagebreak()
  side(2 * s + 2, total - 2 * s - 1)
}
