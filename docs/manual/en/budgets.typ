#import "../style.typ": *

= Budgets <budgets>

A budget is a limit you set yourself: how much you want to spend on something each month, for
example 300 on groceries or 60 on eating out. #name then shows you, as the month goes on, how much
of it you've used and how much is left.

Open #ui[Budget] in the sidebar. It shows one month; the arrows beside the month at the top go to
the month before or after.

#screenshot("budget.webp", [The Budget page: a red bar means that budget is used up])

== Setting a budget

#screenshot("budget-add.webp", [Adding a budget: the form opens on the right])

+ Click #ui[Add budget] at the top right.
+ Choose the *category*, such as Groceries.
+ Type the *limit*: how much you want to spend in it each month.
+ Under #ui[Applies to], choose:
  - #ui[Every month from] this month, for your usual limit. It stays until you change it.
  - #ui[Only] this month, for a one-off, such as a month with a birthday or a holiday. After that
    month, your usual limit applies again.
+ Click #ui[Save].

Under #ui[Spending without a budget], near the bottom, #name lists what you spent in categories
that have no budget yet. #ui[Add budget] beside one gives it one straight away.

== Reading the Budget page

The three boxes at the top add up all your budgets: how much you #ui[Budgeted], how much you've
#ui[Spent], and how much is #ui[Left].

Below, each budget has a bar. It fills up as you spend, and turns red when you've gone over the
limit. On the right you see how much you've spent of the limit, and how much is left or how much
you're over.

#screenshot("budget-unfolded.webp", [A budget opened: the month, day by day])

Click a budget to open it and see more:

- a chart of the month: the blue line is what you've spent so far, the grey line how you'd spend
  if you spread the limit evenly over the month. Above the grey line means you're spending faster;
- how much you've spent per day, and how much you can still spend per day until the month ends;
- the month's transactions in that category. Click one to open it.

To change or remove a budget, open it and click #ui[Edit budget].

== Budgets in the sidebar

The sidebar shows this month's budgets below your accounts, so you can keep an eye on them from
every page. Right-click the #ui[Budget] heading there to sort them. #ui[Settings > Appearance] sets
whether all of them are shown, or only the first few.
