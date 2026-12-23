#import "../style.typ": *

= Troubleshooting <troubleshooting>

Don't worry: your data is hard to lose. #name makes backups on its own (@backups), and it asks
before it deletes anything. Here are the problems you might run into, and what to do.

== I deleted something by mistake

#name has no #emph[undo]. But it has backups: by itself, it makes one every day when it starts
(@backups).

+ First, click #ui[Back up now…] under #ui[Settings > Backup] and save a copy of what you have now.
  Then nothing is lost, whatever happens next.
+ Go back to a backup from before the mistake (@restore).
+ Anything you did after that backup is missing now. Add it again, or read your bank's file in
  once more (@import): #name skips the transactions it already has.

== The balance doesn't match my bank

This happens to everyone now and then. Most often:

- *A transaction is missing*, for example cash you took out, or a payment you forgot. Compare the
  list with your bank statement, one month at a time (@transactions shows how to choose a month).
- *The initial balance was a little off* when you added the account.
- *A transaction is there twice.* #name skips transactions it already has when it reads a file,
  but one typed in by hand can still come in again from the bank's file. Delete one of them.

If you can't find it, let #name put it right with a correction (@correct-balance). Your reports
and budgets stay correct.

== The same transactions are there twice after reading a file

#name recognises transactions it already has and leaves them out, by their date, amount, payee and
description. If your bank changed one of these, for example how it writes the payee, they look new
to #name. Select the extra ones and delete them (@transactions). Check that the importer's
#ui[Import identical transactions] box, under #ui[More options], isn't ticked.

== A rule put transactions in the wrong category

Open the rule under #ui[Settings > Rules] and make its condition stricter, or delete it (@rules).
Then select the wrong transactions in the list and use #ui[Set category] to put them right
(@transactions).

== A rule gave payees the wrong name

When you change the new name a rule gives, or take it away, #name shows you the transactions the
rule renamed:

#screenshot("renamed-payees.webp", [After changing a rule: the transactions it renamed], width: 85%)

Tick the ones to change. #ui[Restore] (with the number of ticked ones) gives them back the name your bank used; #ui[Keep names]
leaves them as they are. To fix a single transaction, open it: #ui[Restore] next to the payee gives
back the bank's name.

== Amounts look strange, like 1.234,56 instead of 1,234.56

Choose how amounts are written under #ui[Settings > Currency] (@settings).

== #name can't open your data when it starts

#step(1, "startup-database.webp", width: 8.4cm)[
  Usually this means a *newer version* of #name has opened your data before, and this one is
  older. Install the newest version (@installing), and everything opens again.

  If you need your money now, #name offers to open your latest backup, another data file, or to
  start with an empty one. Your data file stays as it is in every case: nothing is deleted.
]

#v(0.4em)
If it still doesn't open, please tell us (@help).

== The manual doesn't open

#ui[Help] (the question mark beside #ui[Settings]) and #key[F1] open this manual in your computer's program for PDF files. If nothing
happens, your computer may have no such program. Install one (any free PDF reader will do), or,
on Windows, open the manual from the Start menu: #ui[Liora Manual].
