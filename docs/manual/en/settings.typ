#import "../style.typ": *

= Settings <settings>

Click #ui[Settings] in the sidebar. The list on the left has the sections; click one to see its
settings. In the first four sections, a change takes effect when you click #ui[Apply] at the bottom;
#ui[Revert] throws it away. The other sections save changes straight away.

== Currency

#screenshot("settings-currency.webp", [#ui[Settings > Currency]])

/ Currency: US dollar, euro, pound, yen or Swiss franc, or #ui[Custom] to type a symbol of your own.
/ Symbol position: whether the symbol comes before the amount (\$100) or after it (100 €).
/ Decimal separator and Thousands separator: how amounts are written, such as 1,234.56 or
  1.234,56.

These are kept with your data, so they stay the same if you open it on another computer.

== Transactions

#screenshot("settings-transactions.webp", [#ui[Settings > Transactions]])

/ Fast entry: after you save a new transaction, a new, empty one opens straight away. Handy for
  typing in many at once.
/ Show checkboxes: tick boxes in the list for selecting several transactions.
/ Suggest categories: let your rules (@rules) suggest a category while you type in a transaction.

== Appearance

#screenshot("settings-appearance.webp", [#ui[Settings > Appearance]])

/ Theme: #ui[Light], #ui[Dark], or the same as your computer.
/ Language: English or German. It changes when #name starts again; #ui[Restart now] does that for
  you.
/ Colours, red expenses, report width, sidebar budgets: small changes to how things look. Try
  them; you can always switch them back.

== Import

#screenshot("settings-import.webp", [#ui[Settings > Import]])

What the importer (@import) assumes about bank files when it can't tell. You rarely need to change
this. Leave both #ui[Detect …] boxes ticked, and #name works out by itself how your bank's file is
written.

== Account types

#screenshot("settings-account-types.webp", [#ui[Settings > Account types]])

The types you can choose when you add an account (@accounts). To rename a type, click its name and
type. To add one, type it in the empty box at the bottom and click #ui[Add type]. Next to each type
you see how many accounts use it; a type that's in use can't be deleted.

#pagebreak()
== The other sections

/ Categories: see @categories.
/ Rules: see @rules.
/ Backup: see @backups.
/ About: which version of #name you have. #ui[User manual] opens this manual, and
  #ui[Copy technical information] copies details that help when you report a problem (@help).

#ui[Restore defaults] at the bottom puts the first four sections back as they were when you
installed #name. Your data isn't touched. #ui[Advanced settings] is for experts; you don't need it.
