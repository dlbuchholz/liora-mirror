// The English user manual. cmake/Manual.cmake makes it into Liora-Manual.pdf; the look is in
// style.typ, the chapters in en/. A translation gets its own entry file like this one and its own
// folder of chapters.

#import "style.typ": *
#show: manual.with(lang: "en", title: "User manual", subtitle: "Personal finance on your own computer")

#include "en/welcome.typ"
#include "en/installing.typ"
#include "en/getting-started.typ"
#include "en/first-steps.typ"
#include "en/accounts.typ"
#include "en/transactions.typ"
#include "en/import.typ"
#include "en/categories-rules.typ"
#include "en/budgets.typ"
#include "en/dashboard.typ"
#include "en/reports.typ"
#include "en/data.typ"
#include "en/settings.typ"
#include "en/troubleshooting.typ"
#include "en/help.typ"
#include "en/shortcuts.typ"
#include "en/glossary.typ"
