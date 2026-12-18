# MARKDOWN COMMANDS
## Introduction
1. What markdown is
    Plain text with symbols that a renderer converts into formatting.\
    The text stays readable even without a renderer.

2. File extension
    ```bash
    notes.md
    ```

3. Standards
    1. CommonMark: the precise standard (2014).
    2. GFM (GitHub Flavored Markdown): CommonMark plus tables, task lists and strikethrough.

4. Golden rules
    1. Leave a blank line between different blocks (headers, lists, code, tables).
    2. Be consistent: one bullet character, one indent width.
    3. Structure first, decoration second.

## Headers
1. Syntax
    One to six `#`, then a **space**, then the text.
    ````markdown
    # Level 1 (title, use only one)
    ## Level 2 (section)
    ### Level 3 (subsection)
    #### Level 4
    ##### Level 5
    ###### Level 6
    ````

2. Rules
    1. The space after `#` is mandatory. `#Title` may fail.
    2. Never skip down a level: `#` then `##` then `###`.
    3. Going back up is fine: `###` then `##`.
    4. Leave a blank line before and after a header.
    5. More `#` means lower in the outline, not just smaller text.

3. Table of contents
    Every header gets an anchor: lowercase, spaces become dashes.
    ````markdown
    ## How it works
    [jump to it](#how-it-works)
    ````

## Paragraphs and line breaks
1. New paragraph
    Leave a **blank line** between them.

2. Single newline
    Ignored. Two lines with no blank line between merge into one paragraph.

3. Forced line break inside a paragraph
    1. End the line with a backslash `\` (preferred).
    2. Or end the line with two spaces (invisible, editors often delete them).
    ````markdown
    Line one.\
    Line two.
    ````

## Text emphasis
1. Italic
    `*italic*` or `_italic_`

2. Bold
    `**bold**` or `__bold__`

3. Bold and italic
    `***both***`

4. Strikethrough (GFM)
    `~~struck~~`

5. Rules
    1. No spaces between the symbols and the text. `** bold **` fails.
    2. Prefer `*` over `_`, because `snake_case_name` can break with underscores.

6. Underline
    Markdown has **no** underline syntax.\
    Raw HTML works on some platforms: `<u>text</u>`.

## Code
1. Inline code
    Wrap in single backticks.
    ````markdown
    The `strcpy()` function does not check length.
    ````
    Nothing inside is processed, so `**not bold**` stays literal.

2. Code block (fenced)
    Three backticks, then the language, then the code, then three backticks to close.
    ````markdown
    ```c
    char buf[8];
    strcpy(buf, input);   // comment in C style
    ```
    ````

3. Common language tags
    `bash`, `c`, `cpp`, `python`, `asm`, `json`, `yaml`, `javascript`, `text` (no highlighting).

4. Comments inside code blocks
    1. Markdown does not process the inside of a fence.
    2. Use the comment style of the language: `//` in C, `#` in bash and python.
    3. A `#` comment in a bash block does **not** become a header.

5. Showing a fence inside a fence
    Use **four** backticks on the outside and three on the inside.

6. Markdown's own comment (visible only in the raw file)
    ````markdown
    <!-- TODO: add a diagram here -->
    ````

## Lists
1. Unordered (bullets)
    Use `-`, `*` or `+`. Pick one, `-` is recommended.
    ````markdown
    - Stack
    - Queue
    ````

2. Ordered (numbered)
    ````markdown
    1. First
    2. Second
    3. Third
    ````
    1. Only **numbers** work. `a.` is not a list.
    2. Only the first number matters: `1. 1. 1.` renders as 1, 2, 3.
    3. For letters you need raw HTML: `<ol type="a">`.

3. Task lists (GFM)
    ````markdown
    - [x] done
    - [ ] not done
    ````

4. Mixing
    Bullets and numbers can be nested inside each other at any level.

## Nesting
1. Nested lists
    A child must be indented to at least where its parent's **text** starts.
    1. `- ` is 2 characters wide, so a child needs at least 2 spaces.
    2. `1. ` is 3 characters wide, so a child needs at least 3 spaces.
    3. 4 spaces per level is a safe habit for everything.
    ````markdown
    - Level 1
        - Level 2
            - Level 3
    ````

2. Failure signs
    1. Indented too little: the item becomes a sibling, not a child.
    2. Indented too much (4 or more beyond the parent's text): it becomes a code block.

3. Content inside a list item
    Indent code, paragraphs and tables to the same column as the item's text, with blank lines around them.
    `````markdown
    1. Declare the buffer

       ```c
       char buf[8];
       ```

       This reserves 8 bytes.
    `````

4. Nesting plain sentences
    Plain indentation does nothing, so wrap the sentences in a structure that can have children.
    1. Nested list: indent each level.
    2. Nested blockquote: add one `>` per level.
    3. `&emsp;` entities: marker-free indent, but a hack.

5. Tabs
    Tabs usually work (1 tab = 4 columns), but spaces are safer.\
    Set your editor to insert spaces when you press Tab.

## Links and images
1. Link
    `[visible text](https://example.com)`

2. Image
    `![alt text](images/maze.png)`\
    The `!` in front is what makes it an image.

3. Link to a file next to the note
    `[bubble sort code](../src/bubble_sort.c)`

4. Link to a header in the same file
    `[Complexity](#complexity)`

## Blockquotes
1. Single
    `> quoted text`

2. Nested
    ````markdown
    > Level 1
    > > Level 2
    > > > Level 3
    ````

3. GitHub alerts (colored callouts, GitHub only)
    ````markdown
    > [!WARNING]
    > This function does not check bounds.
    ````
    Types: `NOTE`, `TIP`, `IMPORTANT`, `WARNING`, `CAUTION`.

## Horizontal rule
1. Syntax
    `---` on its own line.

2. Trap
    Without a blank line above it, `---` turns the text above into a level-2 header.

## Tables (GFM)
1. Syntax
    ````markdown
    | Structure   | Access | Insert |
    |-------------|--------|--------|
    | Array       | O(1)   | O(n)   |
    | Linked list | O(n)   | O(1)   |
    ````
    1. Line 1: header row, columns separated by `|`.
    2. Line 2: separator row (required), the number of dashes does not matter.
    3. Line 3 onward: data rows.

2. Column alignment
    Colons in the separator row.
    ````markdown
    | Left | Center | Right |
    |:-----|:------:|------:|
    | a    |   b    |     c |
    ````

## Escaping
1. Show a symbol literally
    Put a backslash before it.
    ````markdown
    \*not italic\*
    \# not a header
    ````

## Alignment and color
1. Markdown has no syntax for either
    It describes structure, not appearance.

2. Center text (raw HTML, blank lines are required)
    ````markdown
    <div align="center">

    # Centered title

    </div>
    ````

3. Colors and background
    1. Decided by the renderer's theme (VS Code, GitHub, Obsidian), not by the file.
    2. `<span style="color:red">text</span>` works in some apps and is stripped on GitHub.

## YAML front matter (optional)
1. What it is
    Facts **about** the note, stored on line 1 between two `---` lines.\
    It is not part of Markdown, so a tool must read it for it to do anything.
    ````markdown
    ---
    title: Bubble Sort
    status: understood
    tags: [sorting, c]
    code: src/algorithms/bubble_sort.c
    ---
    ````

2. Rules
    1. The opening `---` must be on line 1, nothing before it.
    2. Format is `key: value`, with a space after the colon.
    3. Spaces only, YAML forbids tabs.
    4. Quote values that contain a colon: `title: "Pointers: a first look"`.

3. When to use it
    1. Skip it if you only read your notes yourself.
    2. Add it when a tool or program needs to filter notes by status or tag.
    3. Do not put headers in YAML, a program can read them from the body.

## Common mistakes
1. `#Title` with no space.
2. Skipping header levels.
3. Two lines with no blank line or `\`, which merge into one.
4. Using `a. b. c.` for an ordered list.
5. Over-indenting by 4 or more, which turns text into a code block.
6. Forgetting the language after the opening fence.
7. Spaces inside the emphasis symbols: `** bold **`.
8. No blank line before `---`, which makes a header instead of a line.

## Quick preview in VS Code
1. `Ctrl+Shift+V`: open the rendered preview.
2. `Ctrl+K V`: open the preview beside the file.
3. `Ctrl+Shift+O` then `@`: jump between headers.
