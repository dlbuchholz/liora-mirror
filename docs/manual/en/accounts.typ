#import "../style.typ": *

= Accounts <accounts>

An account is any place you keep money: a bank account, savings, a credit card, an investment,
or the cash in your wallet. Every transaction belongs to one account. The sidebar lists your
accounts with how much is in each; #ui[All accounts] at the top adds them all up.

== Adding an account

#step(1, "add-account.webp")[
  Click #ui[Add account] in the sidebar, under your accounts.

  Type a *name*, choose a *type*, and enter the *initial balance*: how much is in the account
  today.

  Then click #ui[Add account].
]

#v(0.4em)
The type only sorts your accounts; you can add types of your own under
#ui[Settings > Account types] (@settings). The initial balance counts towards the account's balance,
but not as income: it's money you already had.

#tip[Going to read your bank's files into #name (@import)? Then you can also make the account while
importing. Its balance then comes from the transactions in the file.]

== What you can do with an account

Click an account in the sidebar to see only its transactions. *Right-click* it (click it with the
right mouse button) for more:

#grid(columns: (1fr, 4.6cm), column-gutter: 1.2em,
  [
    / Show transactions: the same as clicking it.
    / Correct balance…: when #name shows a different balance than your bank (below).
    / Enter balances…: many days' balances at once (below).
    / Edit account…: change its name or type (below).
    / Delete account…: remove it (below).
  ],
  screenshot("account-menu.webp", [The menu of the account Checking]))

== Changing an account's name or type

#step(1, "edit-account.webp")[
  Right-click the account and choose #ui[Edit account…].

  Type the new name, or choose another type, and click #ui[Save]. The account's transactions stay
  as they are.
]

== When the balance doesn't match your bank <correct-balance>

Now and then the balance #name shows won't be the same as your bank's: a transaction was
forgotten, or the initial balance was a little off. You don't have to hunt for the mistake. Tell
#name the right balance, and it adds a #emph[correction] for the difference.

#step(1, none)[
  Right-click the account in the sidebar and choose #ui[Correct balance…].
]

#step(2, "correct-balance.webp")[
  Choose the day, and type in the balance your bank shows for the end of that day.
  #ui[Balance in #name] shows what #name has, so you can see the difference.
]

#step(3, none)[
  Click #ui[Add correction]. The balances now match.
]

#v(0.4em)
A correction changes the balance, but it doesn't count as income or spending, so your reports and
budgets stay right.

== Entering many balances

Some accounts you don't track payment by payment, such as an investment or a pension: you only
look at their value now and then. For those, enter the values on many days at once:

#step(1, none)[
  Right-click the account and choose #ui[Enter balances…].
]

#step(2, "enter-balances.webp", width: 8.2cm)[
  On each row, enter a date and the account's value at the end of that day. If you keep these in
  a spreadsheet, copy the two columns there and paste them here with #key[Ctrl+V].

  #ui[In #name now] shows what #name has for that day, and #ui[Correction] the difference:
  green adds money, red takes it away.
]

#step(3, none)[
  Click #ui[Add corrections].
]

#v(0.4em)

If a day already has a correction, the new one replaces it, so you can simply enter a day again
after fixing a number.

== Deleting an account

#step(1, "delete-account.webp", width: 8cm)[
  Right-click the account and choose #ui[Delete account…].

  If it has transactions, #name asks what should happen to them:

- #ui[Move transactions to another account] keeps them, in an account you choose. Nothing changes
  in your reports and budgets.
- #ui[Delete the transactions too] removes them as well.

  The button at the bottom says exactly what will happen. Click it, or #ui[Cancel].
]

#v(0.4em)

Deleting can't be undone, except by going back to a backup (@backups).
