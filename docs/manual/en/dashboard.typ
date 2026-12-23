#import "../style.typ": *

= The Dashboard <dashboard>

The Dashboard is the page #name opens with. It sums up the current month at a glance. The numbers
on the picture go with the list below it.

#numbered("dashboard.webp", 1520 / 2360, (
  (1, 0.775, 0.045), (2, 0.222, 0.103), (3, 0.222, 0.232),
  (4, 0.222, 0.555), (5, 0.602, 0.555), (6, 0.222, 0.932),
), [The Dashboard])

#mark(1) *Import and Add transaction.* #ui[Import] reads a file from your bank (@import).
#ui[Add transaction] adds one by hand (@transactions).

#mark(2) *This month in five numbers:*
/ Total balance: how much there is in all your accounts together, and how much that changed this
  month.
/ Income: how much came in this month.
/ Expenses: how much went out this month, compared with last month.
/ Saved: what's left of this month's income after the expenses.
/ Daily average: how much you've spent per day this month so far.

#mark(3) *Cash flow:* income (green) and expenses (red) for each of the last six months. Point at a
month with the mouse to see its numbers.

#mark(4) *Budget:* this month's budgets, and how much of each is used (@budgets). A red bar means a
budget is used up. #ui[Open budget] goes to the Budget page.

#mark(5) *Spending by category:* what this month's money went on, the biggest first.

#mark(6) *Recent transactions:* the latest ones. #ui[All transactions] goes to the Transactions page.

#note[Money moved between your own accounts, initial balances and balance corrections don't count as
income or expenses here. They're your own money, moved or put right.]

== In the dark

If you prefer light text on a dark background, choose #ui[Dark] under
#ui[Settings > Appearance > Theme] (@settings). Everything looks the same, only darker:

#screenshot("dashboard-dark.webp", [The Dashboard in the dark theme])
