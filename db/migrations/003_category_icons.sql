-- The icon a category shows: the name of one of the category icons (assets/icons/category, without
-- ".svg", see CategoryIcons), NULL = none. A name this version doesn't know shows as no icon.
ALTER TABLE categories ADD COLUMN icon TEXT;

-- The starter categories the user hasn't renamed, and the built-in ones, get the icons a new user's
-- have (CategoryIcons::defaultFor)
UPDATE categories SET icon = 'shopping-cart' WHERE starter = 'Groceries';
UPDATE categories SET icon = 'home' WHERE starter = 'Rent';
UPDATE categories SET icon = 'bolt' WHERE starter = 'Utilities';
UPDATE categories SET icon = 'movie' WHERE starter = 'Entertainment';
UPDATE categories SET icon = 'briefcase' WHERE starter = 'Salary';
UPDATE categories SET icon = 'award' WHERE starter = 'Bonus';
UPDATE categories SET icon = 'arrows-exchange' WHERE name = 'Transfer';
UPDATE categories SET icon = 'flag' WHERE name = 'Initial balance';
UPDATE categories SET icon = 'adjustments-horizontal' WHERE name = 'Balance correction';
