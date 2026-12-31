#import "../style.typ": *

= Installing #name <installing>

This chapter takes you through getting #name onto your computer, one click at a time. It takes
about five minutes. You don't need to be an administrator, and nothing you do here can harm your
computer or your other programs.

== Which file do I need?

#name is free. You get it from the download page:

#align(center, link("https://codeberg.org/spectre_0/aion/releases")[*codeberg.org/spectre_0/aion/releases*])

The page lists every version, the newest at the top. Under the newest one you see several files.
You need only one of them:

#table(
  columns: (auto, 1fr), inset: (x: 8pt, y: 6pt), stroke: none, fill: (_, y) => if calc.odd(y) { grey },
  table.header([*Your computer*], [*The file that ends in*]),
  [Windows 10 or 11], [#path[windows-x64-setup.exe]],
  [Windows 7, 8 or 8.1], [#path[windows7-x64-setup.exe]],
  [Fedora, openSUSE and similar], [#path[.rpm]],
  [Ubuntu, Debian, Linux Mint and similar], [#path[.deb]],
  [Any other Linux], [#path[.AppImage]],
)

#tip[Not sure which Windows you have? Press #key[Windows] and #key[R] together, type
#path[winver] and press #key[Enter]. A small window tells you.]

Click the file's name to download it. Your browser saves it in your #ui[Downloads] folder.

Some browsers warn that the file "isn't commonly downloaded". That only means few people have
downloaded this exact file yet. Choose #ui[Keep] (in Edge, open the #ui[...] menu next to the
warning first).

== Installing on Windows

#step(1, none)[
  Open your #ui[Downloads] folder and double-click the file you downloaded, for example
  #path[liora-0.2.1-…-windows-x64-setup.exe].
]

#step(2, none)[
  Windows may show a blue box: *"Windows protected your PC"*. It does this for programs from
  small projects that Microsoft doesn't know yet; it doesn't mean anything is wrong with the file.

  Click #ui[More info], then #ui[Run anyway].
]

#step(3, "installer-welcome.png")[
  The installer opens and welcomes you. Click #ui[Next].
]

#step(4, "installer-license.png")[
  The license says what you may do with #name: use it, share it and change it, for free. Click
  #ui[I Agree].
]

#step(5, "installer-components.png")[
  Here you choose what to install. #name itself is always ticked. Tick #ui[Desktop shortcut] if
  you'd like an icon on your desktop as well. Then click #ui[Next].
]

#step(6, "installer-folder.png")[
  This shows where #name will be installed. There's no need to change it. Click #ui[Install].

  The installer copies the files; this takes a few seconds.
]

#step(7, "installer-finish.png")[
  Done! Leave #ui[Start #name] ticked and click #ui[Finish]. #name opens; carry on with
  @getting-started.
]

From now on you find #name in the Start menu: click #ui[Start] and type #path[Liora]. The Start
menu also has #ui[#name Manual], this manual.

#note[If you can't or don't want to install programs, download the file ending in
#path[windows-x64.zip] instead. Right-click it, choose #ui[Extract All…], open the folder that
appears and double-click #path[Liora.exe]. Everything else works the same.]

=== Windows 7, 8 and 8.1

Install the file ending in #path[windows7-x64-setup.exe] the same way. #name for these versions of
Windows is made with unofficial updates to the tools #name is built with, so it may have problems
the Windows 10 and 11 version doesn't. If something doesn't work, please tell us (@help).

#note[Windows~7 is supported, but only with Service Pack~1 (SP1) installed. Download it
#link("https://www.catalog.update.microsoft.com/Search.aspx?q=KB976932")[here].]

== Installing on Linux

#name comes in three kinds of files for Linux. The easiest way is usually to double-click the
file: your system opens its software centre, and you click #ui[Install]. If that doesn't work,
open a terminal in your #ui[Downloads] folder and type the command below for your file; it asks for
your password.

/ Fedora and similar (.rpm): #path[sudo dnf install ./liora-\*.rpm]
/ openSUSE (.rpm): #path[sudo zypper install ./liora-\*.rpm]
/ Ubuntu, Debian, Linux Mint and similar (.deb): #path[sudo apt install ./liora-\*.deb]

#name then appears in your list of programs.

#note[openSUSE warns that the file isn't signed, which means it can't check who made it. If you
downloaded it from #name's own page, type #key[i] for "ignore" and press #key[Enter].]

The #path[.AppImage] file needs no installing at all: it's the whole program in one file.

+ Right-click it and choose #ui[Properties].
+ Under #ui[Permissions], tick #ui[Allow executing file as program] (the wording varies a little
  between systems).
+ Close the window and double-click the file.

== Updating

#name doesn't update itself yet. When there's a new version, download it and install it the same
way as the first time, right over the old one. Your accounts and transactions are kept, and #name
makes a backup of them before a new version changes anything (@backups).

== Uninstalling

On Windows, open #ui[Settings > Apps > Installed apps], find #name, click the #ui[...] beside it and
choose #ui[Uninstall].

#step(1, "uninstall-confirm.png")[
  The uninstaller shows which folder it removes. Click #ui[Next].
]

#step(2, "uninstall-components.png")[
  #ui[My data] is not ticked, so your accounts and transactions are kept, in case you install #name
  again later. Tick it only if you want them deleted for good. Then click #ui[Uninstall].
]

#v(0.6em)
On Linux, remove #name with your software centre, or with #path[sudo dnf remove liora] (Fedora),
#path[sudo zypper remove liora] (openSUSE) or #path[sudo apt remove liora] (Ubuntu, Debian). Your data stays in your home folder (@data). An AppImage you simply
delete.
