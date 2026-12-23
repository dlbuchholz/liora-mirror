#import "../style.typ": *

= Transactions <transactions>

A transaction is one amount of money going out of an account or coming into it: the groceries,
the rent, your wages. The #ui[Transactions] page lists them by day, the newest at the top. At the
bottom you see what came in (#ui[Income]), what went out (#ui[Expenses]) and the difference
(#ui[Net]), for everything the list shows.

#screenshot("transactions.webp", [The Transactions page])

== Adding a transaction

Click #ui[Add transaction] at the top right, or press #key[Ctrl+N]. A form opens on the right.

+ Choose #ui[Expense] for money you spent, or #ui[Income] for money you got.
+ Enter the *amount*, without a minus sign.
+ Enter the *payee*: who you paid, or who paid you. #name suggests names you've used before;
  press #key[Enter] or click one to take it.
+ Check the *date*. It starts at today.
+ Choose a *category* (what it was for) and the *account*.
+ Add a *description* if you like, then click #ui[Save].

@first-steps goes through this step by step.

#name can fill in the category for you, from your rules (@rules). When it does, it says so, and
#ui[Undo] takes it back.

/ Money back: Got a refund, or did someone pay you back? Add it as #ui[Income], and in the
  category list choose the category you spent the money in: they're listed under #ui[Money back].
  It then lowers what you spent in that category, instead of counting as income.
/ Entering many in a row: Turn on #ui[Fast entry] under #ui[Settings > Transactions]. After you
  save one, a new, empty one opens straight away.

== Changing or deleting a transaction

#screenshot("transaction-edit.webp", [A transaction opened for changing])

Click a transaction in the list. It opens on the right, just like a new one. Change what you need
and click #ui[Save], or click #ui[Delete] to remove it. #ui[Cancel], or the #key[Esc] key, closes
it without changing anything.

If a rule gave the payee a new name, the form also shows the name your bank used, and
#ui[Restore] gives it back.

== Finding transactions

The bar above the list narrows down what it shows:

- Type a few letters in the *search box* (or press #key[Ctrl+F]) to find a payee, a description,
  a category or an account.
- The *arrows and the date* in the middle go back and forward in time: a month at a time, or
  #ui[All time].
- The *category list* shows only one category. Choose #ui[No category] to find the transactions
  you haven't sorted yet.
- #ui[All], #ui[In] and #ui[Out] show everything, only income, or only expenses.

To see only one account's transactions, click the account in the sidebar.

#screenshot("transactions-search.webp", [Searching for "noodle": every transaction with that word,
  and at the bottom what they add up to])

The *date in the middle* of the bar is a button too. Click it to jump to a period, or to any month
of any year:

#screenshot("transactions-period.webp", [Clicking the date opens a list of periods and months])

To see everything again, empty the search box (click the #ui[×] in it) and choose #ui[All time].

== Changing several at once

#screenshot("transactions-selected.webp", [Three transactions selected])

To select several transactions, hold #key[Ctrl] and click each one. Or click the first, hold
#key[Shift] and click the last, to select all in between. (If you'd rather tick boxes, turn on
#ui[Show checkboxes for selecting several transactions] under #ui[Settings > Transactions].)

A blue bar then shows how many you selected and what they add up to. With it you can:

- #ui[Set category]: give all of them the same category;
- #ui[Delete]: remove them all;
- #ui[×], or #key[Esc]: undo the selection.

== Moving money between your own accounts

When you move money from one of your accounts to another, for example into your savings, you
haven't spent it: it's still yours. Enter it twice:

+ as an #ui[Expense] from the account the money left, and
+ as #ui[Income] into the account it went to,

both in the category #emph[Transfer]. #name leaves transfers out of your income, spending and
budgets, so they don't make it look as if you spent more.

#screenshot("transaction-transfer.webp", [The money leaving Checking for Savings: an expense, in the
  category Transfer. Its twin in Savings is the row just above it, as income.])

#tip[If you import both accounts from your bank, both halves come in on their own. You only need to
give them the category #emph[Transfer], or let a rule do it (@rules).]
