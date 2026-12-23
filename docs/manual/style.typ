// The manual's look ("Clean"), shared by every language. manual.typ (and later a translation such
// as manual_de.typ) starts with
//   #show: manual.with(lang: "en", title: "User manual")
// cmake/Manual.cmake passes the program's name and version in with --input, and the fonts in
// fonts/ with --font-path.

#let name = sys.inputs.at("name", default: "Liora")
#let version = sys.inputs.at("version", default: "")

// Liora's colours: the wordmark's ink and green, and the logo's leaf
#let ink = rgb("#1F2A24")
#let green = rgb("#3E8E5E")
#let leaf = rgb("#79D7A1")
#let muted = rgb("#66736C")
#let wash = rgb("#EDF7F1")         // Tips
#let grey = rgb("#EEF1EF")         // Keys

// Source Sans 3, in fonts/ (SIL Open Font License, fonts/OFL.txt)
#let sans = "Source Sans 3"
#let mono = "DejaVu Sans Mono"     // Built into Typst

// A place in the program: a page, a button, a menu item. #ui[Settings > Backup]
#let ui(body) = text(weight: "semibold", fill: green.darken(25%), body)

// A key or shortcut. #key[Ctrl+N]
#let key(body) = box(
  inset: (x: 4pt, y: 0pt), outset: (y: 2.5pt), radius: 3pt, fill: grey,
  text(font: mono, size: 0.8em, body))

// A file, folder or command
#let path(body) = text(font: mono, size: 0.85em, body)

#let callout(label, color, fill, body) = block(
  width: 100%, inset: 11pt, radius: 6pt, fill: fill,
  [#text(fill: color, weight: "bold", label) #h(0.4em) #body])

#let tip(body) = context callout(if text.lang == "de" [Tipp] else [Tip], green, wash, body)
#let note(body) = context callout(
  if text.lang == "de" [Hinweis] else [Note], rgb("#A3661A"), rgb("#FBF3E6"), body)

// A picture from screenshots/: the program's, made by tests/test_rendering.cpp (manualScreenshots),
// and the Windows installer's (see CONTRIBUTING.md). With a caption, or none.
#let picture(file, width: 100%) = box(
  clip: true, radius: 6pt, stroke: 0.5pt + grey.darken(12%),
  image("/docs/manual/screenshots/" + file, width: width))
#let screenshot(file, caption, width: 100%) = figure(picture(file, width: width), caption: caption)
// A picture with numbered marks on it. Each mark is (number, x, y): where it goes, as fractions of
// the picture's width and height. ratio is the picture's height divided by its width.
#let numbered(file, ratio, marks, caption) = figure(layout(size => box(width: size.width, {
  picture(file, width: size.width)
  for (n, x, y) in marks {
    place(top + left, dx: x * size.width - 0.7em, dy: y * size.width * ratio - 0.7em,
      circle(radius: 0.7em, fill: green, stroke: 1.5pt + white,
        align(center + horizon, text(fill: white, weight: "bold", size: 0.9em, str(n)))))
  }
})), caption: caption)
// The number in the text that goes with a mark
#let mark(n) = box(baseline: 0.15em, circle(radius: 0.6em, fill: green,
  align(center + horizon, text(fill: white, weight: "bold", size: 0.8em, str(n)))))

// A numbered step with its picture beside it: what to do on the left, what it looks like on the
// right. #step(1, "installer-welcome.png")[Click #ui[Next].]
// Without a picture (none), the text takes the whole width.
#let step(number, file, body, width: 7.4cm) = block(breakable: false, above: 1.4em, grid(
  columns: if file == none { (1.6em, 1fr) } else { (1.6em, 1fr, width) }, column-gutter: 0.9em,
  text(fill: green, weight: "bold", size: 1.25em, str(number)),
  body,
  ..if file == none { () } else { (picture(file),) }))

#let manual(lang: "en", title: "User manual", subtitle: none, body) = {
  set document(title: name + " – " + title, author: "The " + name + " contributors")
  set text(lang: lang, font: sans, size: 10.5pt, fill: ink)
  set page(paper: "a4", margin: (x: 2.2cm, top: 2.4cm, bottom: 2.6cm))
  set par(justify: false, leading: 0.7em, spacing: 1.15em)
  set heading(numbering: "1.1")
  // References: "Chapter 3" for a chapter, "Section 3.2" below it
  show heading.where(level: 1): set heading(supplement: if lang == "de" [Kapitel] else [Chapter])
  set list(marker: text(fill: green)[•], indent: 0.2em)
  set enum(numbering: n => text(fill: green, weight: "bold", str(n)), indent: 0.2em)
  set terms(separator: h(0.6em), hanging-indent: 1.2em)
  show terms.item: it => block(above: 0.8em, [#text(weight: "semibold", it.term)#h(0.6em)#it.description])
  show link: set text(fill: green)
  set figure(gap: 0.7em)
  show figure.caption: set text(size: 0.9em, fill: muted)
  set table(stroke: (x, y) => (bottom: 0.5pt + grey.darken(10%)), inset: (x: 6pt, y: 6pt))
  show table.cell.where(y: 0): set text(weight: "bold")

  show heading: set text(fill: ink, weight: "bold")
  // A chapter: a new page, its number large in the leaf's green, a short green rule under the title
  show heading.where(level: 1): it => {
    pagebreak(weak: true)
    v(0.6cm)
    if it.numbering != none {
      text(size: 4.2em, weight: "light", fill: leaf, counter(heading).display())
      v(-0.5cm)
    }
    text(size: 2.1em, it.body)
    v(0.1cm)
    line(length: 2.5cm, stroke: 2pt + green)
    v(0.4cm)
  }
  show heading.where(level: 2): it => block(above: 1.8em, below: 0.8em, text(size: 1.3em, fill: green, {
    if it.numbering != none {
      text(fill: leaf.darken(10%), counter(heading).display())
      h(0.5em)
    }
    it.body
  }))
  show heading.where(level: 3): set text(size: 1.08em)
  show heading.where(level: 3): set block(above: 1.4em, below: 0.7em)

  // The title page
  page(margin: (x: 2.2cm, y: 2.4cm), header: none, footer: none, {
    image("/assets/liora-wordmark.svg", width: 3.2cm)
    v(1fr)
    text(size: 3.6em, weight: "bold", title)
    v(0.1cm)
    line(length: 3cm, stroke: 3pt + green)
    if subtitle != none {
      v(0.2cm)
      text(size: 1.3em, fill: muted, subtitle)
    }
    v(4cm)
    if version != "" {
      text(fill: muted, [#name #version])
    }
  })

  // The contents
  {
    show outline.entry.where(level: 1): set block(above: 1.2em)
    show outline.entry.where(level: 1): set text(weight: "bold")
    set outline.entry(fill: repeat(text(fill: grey.darken(25%))[.], gap: 0.3em))
    outline(depth: 2, indent: auto)
  }

  // From here on, the footer: the page in green, then the chapter
  set page(footer: context {
    set text(size: 0.85em, fill: muted)
    let chapters = query(heading.where(level: 1).before(here()))
    text(fill: green, weight: "bold", counter(page).display())
    if chapters.len() > 0 {
      h(0.6em)
      chapters.last().body
    }
  })
  counter(page).update(1)

  body
}
