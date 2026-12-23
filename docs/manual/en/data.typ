#import "../style.typ": *

= Backups and your data <data>

== Where your data is stored

Everything you enter in #name is kept in one file on your computer, the #emph[database]. #name
saves every change to it at once.

#table(
  columns: (auto, 1fr, 1fr), inset: (x: 8pt, y: 6pt), stroke: none,
  fill: (_, y) => if calc.odd(y) { grey },
  table.header([], [*Windows*], [*Linux*]),
  [Your data], [#path[%APPDATA%\\Liora\\app_data.db]], [#path[\~/.local/share/Liora/app_data.db]],
  [Settings], [In the registry], [#path[\~/.config/LeineHive/Liora.conf]],
)

#tip[To open the Windows folder, press #key[Windows] and #key[R] together, type
#path[%APPDATA%\\Liora] and press #key[Enter].]

The database holds your users, accounts, transactions, categories, budgets and rules, and the
currency. The other settings, such as the theme and the language, belong to the computer.

#note[Your data isn't locked with a password. Anyone who can use your computer account, or gets
hold of a copy of the file, can read it. If that worries you, turn on your computer's disk
encryption (on Windows: #emph[BitLocker] or #emph[Device encryption]), and take care where you put
copies.]

== Backups <backups>

A backup is a copy of your data, kept so that you can go back to it if something goes wrong: you
deleted something by mistake, the file got damaged, or your computer broke.

#screenshot("settings-backup.webp", [#ui[Settings > Backup]])

=== Backups #name makes on its own

#name backs up your data on its own, every day, when it starts. Under #ui[Settings > Backup] you
can choose every day, every week, every month, or never, and how many backups to keep. The older
ones are deleted when there are more.

These backups are kept on the same computer, next to your data. They help when you make a mistake,
but not when the computer itself breaks. For that, see the next section.

=== Keeping a copy somewhere safe

Click #ui[Back up now…] and choose where to save a copy: a USB stick, an external disk, or a
cloud folder. Do this every now and then, for example once a month.

=== Going back to a backup <restore>

Under #ui[Settings > Backup], click #ui[Restore…] beside a backup in the list, or
#ui[Restore from file…] for a copy you saved yourself. #name shows you what's in it and asks
before it does anything.

Restoring replaces all your current data with the backup's. But #name first makes a backup of
what you have now, so you can change your mind and go back again.

== Moving to another computer

+ On the old computer, click #ui[Back up now…] in #ui[Settings > Backup] and save the copy on a
  USB stick.
+ Install #name on the new computer (@installing) and open it.
+ Click #ui[Restore from file…] in #ui[Settings > Backup], and choose the copy on the USB stick.