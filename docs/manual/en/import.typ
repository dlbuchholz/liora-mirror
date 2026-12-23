#import "../style.typ": *

= Reading your bank's files <import>

Typing in every payment takes time. Most banks let you download your transactions as a file
from their website or app, often under a name like #emph[Export], #emph[Download] or #emph[CSV].
#name can read that file and add all the transactions in it at once.

#name reads three kinds of files: #emph[CSV] files (the most common kind of bank export), Excel
files (#path[.xlsx]) and LibreOffice files (#path[.ods]).

Don't worry about getting something wrong: #name shows you everything it found before it saves
anything, and you can cancel at any step. If a transaction is already in #name, it's skipped, so
reading the same transactions twice does no harm.

#tip[Not sure where your bank hides its export? Search your bank's help pages for "export
transactions" or "download CSV".]

To start, click #ui[Import] at the top of the Transactions page or the Dashboard. The importer
goes through four steps. You see where you are at the top; #ui[Back] takes you a step back, and
#ui[Next] a step forward.

== Step 1: Choose the file

#screenshot("import-file-chosen.webp", [Step 1: the file and the account it goes into], width: 80%)

+ Click #ui[Choose file…], find the file you downloaded (usually in your #ui[Downloads] folder) and
  click #ui[Open].
+ #name reads it and tells you what it found, for example "5 rows".
+ Under #ui[Import into], choose the account the transactions belong to. If it's not in #name
  yet, choose #ui[New account…] and give it a name.
+ Click #ui[Next].

If the file looks wrong in the next step, come back here and click #ui[Change]: some banks write
their files a little differently, for example with a comma instead of a point in amounts, and you
can tell #name so.

== Step 2: Which column is what?

#screenshot("import-columns.webp", [Step 2: #name has found the columns], width: 80%)

A bank's file is a table. Here #name shows which column it uses for what, and an example from
your file beside each, so you can check. Usually it has guessed right, and you just click
#ui[Next].

If an example looks wrong, for example a payee where the date should be, click the box beside it
and choose the right column. Only the *date* and the *amount* are needed; choose
#ui[(Not in the file)] for anything your bank doesn't have.

#ui[More options] has settings that are rarely needed:

/ Income or expense: Usually the minus sign says it: minus is money out, plus is money in. If
  your bank does it the other way round, or has a separate column for it, choose that here.
/ Import identical transactions: Normally, a transaction just like one already in #name (same
  day, amount, payee and description) is skipped. Turn this on if you really have two the same,
  like two coffees on one day.
/ Skip rows that can't be read: Normally, one row #name can't read stops everything, so nothing
  is half done. Turn this on to leave such rows out instead.

== Step 3: Categories

#screenshot("import-categories.webp", [Step 3: categories in the file, and what they become], width: 80%)

This step only appears if your bank sorts transactions into categories too. For each of the bank's
categories, #name shows which of yours it becomes. Where you have none that fits, #name makes a new
one; click the box to choose one of yours instead. #ui[All new categories] can also import them
without a category, to sort later.

== Step 4: Check and import

#screenshot("import-review.webp", [Step 4: what will be imported], width: 80%)

The last step shows what's about to happen: how many transactions are #ui[New], how many are
already in #name and will be skipped, and how many couldn't be read.

- #ui[Use my rules] lets your rules (@rules) give the new transactions a category and a tidier
  payee name.
- Under #ui[Your bank says], you can type in the balance your bank shows for the last day in the
  file. #name then tells you whether the balances match after the import, and if they don't, it
  can add a correction (@correct-balance). You can leave it empty.

Click #ui[Import] to save the transactions. #name tells you how many it added.

#tip[Import regularly, for example once a month. It's fine if one file overlaps the last one:
transactions already in #name are skipped. But if there's a gap between two files, the
transactions in it are missing, and the balance check in step 4 shows that.]
