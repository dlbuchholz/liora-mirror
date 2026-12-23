#import "../style.typ": *

= Categories and rules <categories-rules>

== Categories <categories>

A category says what money was for: Groceries, Rent, Eating out, Salary. Giving each transaction a
category is what lets #name tell you where your money goes. Each category is either for expenses
or for income, and has a colour and an icon (a small picture), so you can spot it quickly.

#name starts you off with a set of categories. Change them to suit you under
#ui[Settings > Categories].

#screenshot("categories.webp", [#ui[Settings > Categories], with Groceries open])

/ Add a category: Click #ui[Add category]. Type a name, choose #ui[Expense] or #ui[Income], pick a
  colour and an icon, and click #ui[Save].
/ Change a category: Click it in the list. Change its name, colour or icon, and click
  #ui[Save].
/ Two categories for the same thing: Open one and choose #ui[Merge into…] and the other one. All
  its transactions and budgets move to the other category, and the first one is removed.
/ Delete a category: Open it and click #ui[Delete]. Its transactions are kept, without a category,
  and its budgets are removed.

=== Choosing an icon

#step(1, "category-icons.webp", width: 9cm)[
  Open the category and click the button next to #ui[Icon]. A list of icons opens, in groups
  such as #emph[Home and food] and #emph[Transport].

  Click the one you like. The empty square at the top means no icon: the category then shows a
  dot in its colour instead.

  Click #ui[Save]. The icon now appears wherever the category does: in the list of transactions,
  the budgets, the sidebar and the Dashboard.
]

#v(0.4em)
Three categories are built in and can't be changed: #emph[Initial balance],
#emph[Balance correction] and #emph[Transfer]. #name uses them for money that isn't really income
or spending, so it leaves them out of your totals.

== Rules <rules>

A rule sorts transactions for you, so you don't have to pick the same category again and again.
It's a sentence like this:

#align(center)[_When the payee contains "Oak Street", the category is Rent._]

Rules are used when you read in your bank's files (@import), and they can suggest a category while
you type in a transaction yourself.

#screenshot("rules.webp", [#ui[Settings > Rules]: two rules, and a new one being made])

=== Making a rule

+ Open #ui[Settings > Rules] and click #ui[New rule].
+ Under #ui[When], say what the rule looks for. Choose what to look at, such as the #ui[Payee], how
  to compare (#ui[contains], #ui[is] or #ui[starts with]), and type the text.

  You can also look at the description, the amount (#emph[between] two amounts), whether it's an
  expense or income, or the account. Click #ui[Add condition] to look at more than one thing, and
  choose whether #ui[all] of them must match, or #ui[any] one is enough.
+ Tick #ui[Set category to] and choose the category.
+ Click #ui[Save].

While you make a rule, #name shows how many of your transactions it would match, so you can see
straight away whether it works.

#tip[Banks often write payees in a way that's hard to read, such as "OAK STREET APTS 4471". Tick
#ui[Rename payee to] and type a tidy name, and your lists and reports become much easier to read.
#name remembers the bank's name, so the rule still recognises the transactions next time.]

=== Which rule wins

If several rules match a transaction, the one highest in the list wins. Use the small arrows
beside a rule to move it up or down: put rules for one particular shop above general ones.

=== Sorting the transactions you already have

A new rule is used from now on. To let it sort transactions you entered earlier too, click
#ui[Apply to existing transactions…] at the bottom.

#step(1, "apply-rules.webp", width: 8cm)[
  #name lists every transaction your rules would change, and how. Nothing changes until you
  click the button at the bottom.

  Normally only transactions without a category are changed. Untick
  #ui[Only transactions without a category] to let rules change the others too.
]

#v(0.4em)
If you later change or delete a rule that renamed payees, #name asks whether those transactions
should keep their new names or get the bank's names back.
