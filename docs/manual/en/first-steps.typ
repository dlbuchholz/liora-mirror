#import "../style.typ": *

= Your first ten minutes <first-steps>

This chapter walks you through the three things everyone does first: adding the account your
money is in, adding something you spent, and seeing it on the Dashboard. Take your time; you can
change or delete everything you enter here later.

== Add your bank account

In #name, an #emph[account] is any place you keep money: your bank account, your savings, a
credit card, or the cash in your wallet. Start with the one you use most, usually your everyday
bank account.

#step(1, none)[
  In the sidebar, under #ui[Accounts], click #ui[Add account].
]

#step(2, "add-account.webp")[
  Give the account a *name* you'll recognise, such as "Everyday account" or your bank's name.

  Leave the *type* as it is, or pick another one: it only helps you sort your accounts.

  For the *initial balance*, look at your bank account (on your bank's website, in its app, or on
  your last statement) and type in how much is in it today. Use a minus sign if you're overdrawn.
]

#step(3, none)[
  Click #ui[Add account]. Your account appears in the sidebar, with its balance beside it.
]

#tip[Got more accounts, such as savings or a credit card? Add each of them the same way. Cash in
your wallet can be an account too.]

== Add something you spent

Every time money goes out of an account or comes in, that's a #emph[transaction]. Let's enter one,
for example the groceries you bought today.

#step(1, none)[
  Click #ui[Transactions] in the sidebar, then the blue #ui[Add transaction] button at the top
  right.
]

#v(0.4em)
#screenshot("transaction-new.webp", [A new transaction opens on the right of the window])

#step(2, none)[
  At the top, #ui[Expense] is chosen, because you spent money. (For money you got, such as your
  wages, you'd click #ui[Income].)
]

#step(3, none)[
  Fill in the boxes from top to bottom. Click a box to type in it, or press #key[Tab] to move to the
  next one.

  / Amount: how much you paid, such as #path[23.40]. No minus sign: #ui[Expense] already says the
    money went out.
  / Payee: who you paid, such as the name of the shop. Next time, #name suggests the names
    you've used before.
  / Date: today, already filled in. Change it if you're entering something from another day.
  / Category: what the money was for. Click the box and choose #emph[Groceries].
  / Account: the account the money left. If you have only one, it's already chosen.
  / Description: anything you'd like to remember about it. You can leave it empty.
]

#step(4, none)[
  Click #ui[Save]. The transaction appears in the list, under today's date, and your account's
  balance in the sidebar goes down by the amount.
]

#v(0.4em)
Made a mistake? Click the transaction in the list. It opens again on the right: change what you
need and click #ui[Save], or click #ui[Delete] to remove it.

== See it on the Dashboard

Click #ui[Dashboard] at the top of the sidebar. It now shows your balance, what you've spent this
month, and, under #ui[Spending by category], that the money went on groceries. The more you
enter, the more the Dashboard can tell you.

== What next?

You now know the basics. From here, pick what suits you:

- *Typing everything in is too much work?* Most banks let you download your transactions as a
  file, and #name can read it: @import.
- *Want to spend less on something?* Give it a monthly limit: @budgets.
- *Curious where your money goes over a few months?* Look at @reports.
- *Want to sort things your own way?* Add, rename or remove categories: @categories.

#tip[A good habit: once a week, or once a month, enter or import what's new, and check that the
balance #name shows matches your bank's. If it doesn't, @correct-balance shows how to put it
right.]
