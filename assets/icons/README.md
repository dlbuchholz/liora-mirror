# Icons

Monochrome 24×24 stroke icons used by the sidebar, the settings and the pages. They are bundled as Qt
resources (`:/icons/<name>.svg`) and tinted at runtime to match the theme.

## Origin and license

The icons are based on [Tabler Icons](https://tabler.io/icons) (MIT License,
see `LICENSE` in this folder):

| File                | Tabler icon             |
|---------------------|-------------------------|
| `dashboard.svg`     | `layout-dashboard`      |
| `transactions.svg`  | `arrows-exchange`       |
| `budget.svg`        | `wallet`                |
| `reports.svg`       | `chart-bar` (simplified)|
| `settings.svg`      | `adjustments-horizontal`|
| `chevron-down.svg`  | `chevron-down`          |
| `chevron-up.svg`    | `chevron-up`            |
| `chevron-left.svg`  | `chevron-left`          |
| `chevron-right.svg` | `chevron-right`         |
| `chevrons-left.svg` | `chevrons-left`         |
| `chevrons-right.svg`| `chevrons-right`        |
| `plus.svg`          | `plus`                  |
| `currency.svg`      | `coin`                  |
| `appearance.svg`    | `contrast`              |
| `import.svg`        | `file-import`           |
| `tag.svg`           | `tag`                   |
| `code.svg`          | `code`                  |
| `restore.svg`       | `restore` (simplified)  |
| `search.svg`        | `search`                |
| `database.svg`      | `database`              |
| `info.svg`          | `info-circle`           |
| `x.svg`             | `x`                     |
| `sparkle.svg`       | `sparkles` (its big star, filled) |
| `bank.svg`          | `building-bank`         |
| `maximize.svg`      | `arrows-maximize`       |
| `minimize.svg`      | `arrows-minimize`       |
| `dots.svg`          | `dots`                  |
| `trash.svg`         | `trash`                 |
| `inbox.svg`         | `inbox`                 |
| `check.svg`         | `check`                 |

## Category icons

The icons in `category/` are the ones categories can pick from (`src/categoryicons.cpp`), bundled
as `:/icons/category/<name>.svg`. Each file is the Tabler outline icon of the same name, taken from
`@tabler/icons` 3.60.0 with the invisible bounding box removed and the stroke set to black for tinting:

`shopping-cart`, `tools-kitchen-2`, `coffee`, `home`, `bolt`, `droplet`, `flame`, `wifi`,
`device-mobile`, `armchair`, `car`, `gas-station`, `bus`, `train`, `plane`, `bike`, `parking`,
`stethoscope`, `pill`, `shirt`, `scissors`, `paw`, `baby-carriage`, `school`, `book`, `gift`,
`movie`, `music`, `ball-football`, `beach`, `heart`, `briefcase`, `award`, `cash`, `credit-card`,
`receipt`, `receipt-tax`, `shield-check`, `pig-money`, `trending-up`, `building-bank`, `repeat`,
`arrows-exchange`, `flag`, `adjustments-horizontal`, `tag`, `pizza`, `glass-full`, `cake`, `tool`,
`hammer`, `plant-2`, `trash`, `package`, `truck`, `motorbike`, `scooter`, `charging-pile`,
`skateboard`, `swimming`, `run`, `barbell`, `device-gamepad-2`, `ticket`, `camera`, `palette`,
`tent`, `christmas-tree`, `dental`, `eyeglass`, `smoking`, `gavel`, `users-group`,
`building-community`, `speakerphone`, `id-badge-2`, `building-church`, `server`, `cloud`,
`world-www`, `code`, `device-desktop`, `cpu`, `device-tv`.

Categories store the file name without `.svg`, so a file must keep its name once released. A new
icon needs its file here and an entry in `src/categoryicons.cpp`.
