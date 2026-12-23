#import "../style.typ": *

= Keyboard shortcuts <shortcuts>

You can do everything with the mouse. But if you like the keyboard, these save a few clicks.

#table(
  columns: (auto, 1fr, auto),
  table.header([*Keys*], [*What they do*], [*Where*]),
  key[F1], [Open this manual], [Anywhere],
  key[Ctrl+N], [Add a transaction], [Transactions],
  key[Ctrl+N], [Add a budget], [Budget],
  key[Ctrl+F], [Go to the search box], [Transactions],
  key[Delete], [Delete the selected transactions], [Transactions],
  key[Esc], [Close the form, or undo the selection], [Transactions],
  [#key[Ctrl] + click], [Select one more transaction, or one less], [Transactions],
  [#key[Shift] + click], [Select all the transactions in between], [Transactions],
  key[Ctrl+V], [Paste balances from a spreadsheet], [Enter balances],
)
