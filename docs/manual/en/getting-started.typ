#import "../style.typ": *

= Getting started <getting-started>

== Opening #name

If you just installed #name and left #ui[Start #name] ticked, it's already open. Otherwise:

/ Windows: click #ui[Start], type #path[Liora] and press #key[Enter]. Or double-click the #name
  icon on your desktop, if you chose to have one.
/ Linux: open your list of programs and click #name.

== Who's using #name?

#name first asks who you are. Several people can use #name on the same computer, each with their
own money kept apart, so each of you gets a #emph[user]. Usually there's just you.

#step(1, "start-window.webp")[
  The first time, #name has nobody to show yet, so it goes straight to adding you. Later, this
  window shows a card for each user: click yours to open it.
]

#step(2, "start-add-user.webp")[
  Type your *name*, and a short *username*, for example your first name in small letters. Neither
  is a login: they only tell users apart.

  Click #ui[Add and open].
]

#v(0.4em)
#name opens and is ready to use. It has already made a few things for you to start with:

- a list of *categories*, such as Groceries, Rent and Salary, to sort your spending into
  (@categories). You can rename them, delete them and add your own;
- a few *account types*, such as Checking and Savings.

#tip[Tick #ui[Open this user automatically next time] if you're the only one using #name: it then
skips this window and opens straight away. To get back to it, click your name at the bottom of the
sidebar and choose #ui[Switch user…].]

== A tour of the window

#grid(columns: (3.6cm, 0.78cm, 1fr), column-gutter: (0.7em, 1.2em),
  picture("sidebar.webp"),
  picture("sidebar-collapsed.webp"),
  [
    On the left is the *sidebar*. You use it to get around #name. At the top are its pages:

    / Dashboard: a summary of this month. This is where #name opens (@dashboard).
    / Transactions: everything you've spent and earned (@transactions).
    / Budget: the limits you set yourself for each month (@budgets).
    / Reports: charts of your money over time (@reports).

    Below them are your *accounts*, each with how much is in it, and this month's *budgets*, with
    a bar that fills up as you spend.

    At the bottom are #ui[Settings] and your name. The question mark beside #ui[Settings] is
    #ui[Help]: it opens this manual.

    Need more room? The double arrow beside your name makes the sidebar narrow, as in the second
    picture. Click it again, now below your initials, to make the sidebar wide.
    Not sure what a button does? Rest the mouse on it, and its name appears.

    Click a page in the sidebar, and it fills the rest of the window.
  ])

#tip[Press #key[F1] at any time to open this manual.]

== Where your data is kept

Everything you enter goes into one file on your computer, called a #emph[database]. You don't
need to look after it: #name saves every change at once, so there's no #ui[Save] button to forget,
and you can simply close #name when you're done.

#name also makes backup copies of that file on its own (@backups). @data says where the file is,
in case you want to copy it to another computer.

For most people that's all there is to know. If you'd like a separate database, for example one to
try things out in, the button at the top right of the start window lets you open another one, or
make a new, empty one.
