# VIM COMMANDS
---
## table of content
- [VIM COMMANDS](#vim-commands)
  - [table of content](#table-of-content)
  - [Introduction](#introduction)
  - [Modes](#modes)
  - [movement commands](#movement-commands)
    - [moving within a file.](#moving-within-a-file)
    - [Editing within a file.](#editing-within-a-file)
    - [search and replace text.](#search-and-replace-text)
  - [shell commands](#shell-commands)
    - [usage.](#usage)
---

## Introduction
1. To open a file
    ```vim
    vim filename
    " or
    vim " start vim without a file.
    ```

2. saving a file
    ```vim
    :w
    ```

3. saving and closing a file
   ```vim
   :wq
   ```

4. closing a file without saving
    ```vim
    :q!
    ```

5. close all the windows and exit vim.  
    ```vim
    :qa!
    ```

## Modes
1. Normal Mode
    This is the default mode where you can navigate and manipulate text.\
    press `esc`.
2. Insert Mode
    This is for inserting text.
    1. `i` : insert text before cursor.
    2. `a` : insert text after cursor 
    3. `I` : insert text at beginning of the line.
    4. `A` : insert text at end of the line.
    5. `o` : insert a new line below the cursor.
    6. `O` : insert a new line above the cursor.
   
3. Visual Mode
    This is for selecting text.\
    `v` : enters visual mode from normal.

4. Visual Block
    this selects a rectangular area allowing you to select multiple points in different lines.\
    `ctrl + v`

5. Command line mode.
    This is for executing commands.
    1. `:` : enter command mode.
    2. `/` : to search forward.
    3. `?` : to search backwards.

## movement commands
### moving within a file.
1. `h`: move left.
2. `j`: move down.
3. `k`: move up.
4. `l`: move right.
5. `w`: move to the beginning of the next word.
6. `b`: move to the beginning of the previous word.
7. `e`: move to the end of the current word.
8. `$`: move to the end of the line.
9. `0`: move to the beginning of the line.
10. `gg`: move to the top of the file.
11. `G`: move to the bottom of the file.
    You can specify a line number before G to move to that specific line:\
    `10G`: moves to the 10th line of the file.

### Editing within a file.
1. to select a word in visual mode.
    `v` to enter visual mode **THEN**
    1. `w` to select the next word.
    2. `b` to select the previous word.
    3. `e` to select to the end of the current word.
    4. `0` to select to the beginning of the line.
    5. `$` to select to the end of the line.
    6. `gg` to select from the current position to the top of the file.
    7. `G` to select from the current position to the bottom of the file.
   
2. to select a block of text in visual mode.
    `ctrl + v` to enter visual block mode **THEN**
    `arrow keys` to select a block of text across multiple lines and columns.

3. to copy and paste text.
    - copy
      1. `yy` to copy the current line.
      2. `yw` to copy from the cursor to the end of the current word.
      3. `yb` to copy from the cursor to the beginning of the previous word.
      4. `y$` to copy from the cursor to the end of the line.
      5. `y0` to copy from the cursor to the beginning of the line.
      6. `ygg` to copy from the cursor to the top of the file.
      7. `yG` to copy from the cursor to the end of the file.
      8. `2yy` to copy two lines (or any number of lines by changing the number).
    - paste
      1. `p` to paste the copied text after the cursor.
      2. `P` to paste the copied text before the cursor.

4. to delete text.
    - In visual Mode.
        1. `d` while the text is selected to delete it.
    - In normal mode.
        1. `dd` to delete the current line.
        2. `dw` to delete from the cursor to the end
        3. `db` to delete from the cursor to the beginning of the previous word.
        4. `d$` to delete from the cursor to the end of the line.
        5. `d0` to delete from the cursor to the beginning of the line.
        6. `dgg` to delete from the cursor to the top of the file.
        7. `dG` to delete from the cursor to the end of the file.
        8. `2dd` to delete two lines (or any number of lines by changing the number).
        9. `x` to delete the character after the cursor.
        10. `X` to delete the character before the cursor.
   
5. to undo and redo changes.
    1. `u` to undo the last change.
    2. `ctrl + r` to redo the last undone change.
6. to tab/indent lines
    - in visual mode.
        1. `>` to indent the selected lines to the right.
        2. `<` to indent the selected lines to the left.
    - in normal mode.
        1. `>>` to indent the current line to the right.
        2. `<<` to indent the current line to the left.
        3. `3>>` to indent the current line and the next 3 lines to the right.
        4. `3<<` to indent the current line and the next 3 lines to the left.
    - in insert mode.
        To change the number of spaces inserted when you press `tab`, you can set the `tabstop` option.
          1. `set tabstop=4` to insert 4 spaces when you press tab.
          2. `set tabstop=8` to insert 8 spaces when you press tab (default).
          3. `set tabstop=0` to insert a real tab character when you press tab.
          4. `expandtab` to insert spaces instead of a real tab character when you press tab.
          5. `noexpandtab` to insert a real tab character when you press tab.
          6. `set shiftwidth=4` to use 4 spaces for each step of indentation when you press > or < in visual mode or normal mode.
          6. `set shiftwidth=8` to use 8 spaces for each step of indentation when you press > or < in visual mode or normal mode(default).
          7. `set shiftwidth=0` to use the same number of spaces as tabstop for each stepof indentation when you press > or < in visual or normal mode.
 
### search and replace text.
1. Search for text.
    1. `/` followed by the search term to search forward in the file.\
        ***search forward** means searching from the current cursor position towards the end of the file.*
    2. `?` followed by the search term to search backwards in the file.
        ***search backward** means searching from the current cursor position towards the beginning of the file.*
    3. `*` to search for the word under the cursor forward.
    4. `#` to search for the word under the cursor backward.
    5. `g*` to search for th word under the cursor forward as a substring.
    6. `g#` to search for the word under the cursor backward as a substring.
        After searching, pressing `n` will go to the next occurrence of the search term in the same direction as the original search.\
        1. `N` after searching forward to go to the next occurrence forward.
        2. `n` after searching backward to go to the next occurrence backward.
         
2. Replace text.
   - The structure is `:[range] s /pattern/replacement/ [flags]`.
      - `:` opens the command line.
      - `[range]` says which lines. if you leave out, it means the current line only.
      - `s` is the substitute command.
      - `/pattern/` is what to find. `/replacement/` is what to put there.
      - `[flags]` are single letters at the end, such as `g`.
  
    - symbols that can be used in `[range]`.
        | Symbol | Meaning when used as a range |
        |--------|------------------------------|
        |  .     |  Current line                |
        |  $     |  Last line of the file       |
        |  %     |  Every line in the file      |
        |  1     |  first line                  |
        |  5     |  fifth line                  |
        | 1,$    | The whole file. long version of % |
        | .,$    |current line through last line|
        | .,+2   | two lines below the current line |
        | 5,10   | Lines 5 through 10           |
        | '<, '> | the lines of your last visual selection |

        so `:%s/old/new` is just `:1,$/old/new` typed with one character.

    - This is the test text.
        > strcpy(buf, input);
        > buf buffer buf2 buffer
        > char *p = buf;
        > path: /etc/passwrd
        > a.b a-b axb
        > the cat sat on the mat.
        
        1. replacing plain words, and the g flag.
            ```vim
            :%s/buf/BUF/g
            ```
            - `%` all lines, `s` substitute, find `buf`, put `BUF`, `g` every occurrence per line.
            - Result.
                > strcpy(buf, input);
                > BUF BUFfer BUF2 BUFfer
                > char *p = BUF;
                
                Notice `buffer` became `BUFffer`, because the pattern `buf` matches inside longer words.\

            - Compare usage of `g` on line 2.
                > :2s/buffer/X/
                > :2s/buffer/X/g
                
                - without `g` : `buf X buf2 buffer`. Only the firstmatch per line is replaced.
                - with `g` : `buf X buf2 X`. Every match on that line. 
                - so `g` is there precisely because the default is **first match on each line**
                    | command       | Lines             | Matches per line.    |
                    |---------------|-------------------|----------------------|
                    | `:s/a/b/`     | current line      | first only           |
                    | `:s/a/b/g`    | current line      | all                  |
                    | `:%s/a/b/`    | whole file        | first only           |
                    | `:%s/a/b/g`   | whole file        | all                  |

                - safety flags for `g`.
                    - `c` asks for confirmation on every match **`y` yes, `n` no, `a` all remaining, `q` quit**
                    - `n` replaces nothing and only counts matches `:%s/buf//gn`. Run this first to see how many changes you're about to make.
                    - `i` ignores case, so `:%s/buf/X/gi` also matches `BUF`.

        2. special characters in the pattern.
            The pattern isn't plain text. It's a **regular expression**, so some characters have meaning.
            | char  | Meaning in the pattern                |
            |-------|---------------------------------------|
            | .     | any one character                     |
            | *     | zero or more of the previous item     |
            | [     | start of a character set like [abc]   |
            | ^     | start of line (only at the start of the pattern) |
            | $     | end of line (only at the end of the pattern) |
            | \     | the escape character.                 |
            | /     | ends the pattern (it's the delimiter) |
            | ~     | in the replacement, "the previous replacement text" |

            Making then literals.
            1. a backslash before the character.
                ```vim
                :5s/a\.b/X/g
                ```

                line 5 is `a.b a-b axb`. Without the backslash, `a.b` matches all three words (the `.` matches `.`, `-` and `x`), giving X X X. With `\.` only the real dot matches, giving `X a-b axb`. 
            
            2. \V (very nomagic)
                Placed at the very start of the pattern, it makes almost everything literal, except `\`:
                ```vim
                :5s/\Va.b/X/g
                ```
                same result as method 1, and you don't have to hunt every special character.\
                There are four "magic levels" you can switch to inside a pattern: 

                |prefix | Effect                        |
                |-------|-------------------------------|
                | \v    | very magic. nearly every symbol is special |
                | \m    | magic (the default) |
                | \M    | nomagic: fewer symbol special |
                | \V    | very nomagic: only `\` is special. |

                
        3. whole words only. `\<` and `\>`
            `\<` means **start of a word** and `\>` means **end of a word**.
            ```vim
            :%s/\<buf\>/BUF/g
            ```
            Line 2 becomes `BUF buffer buf2 buffer`. `buffer` and `buf2` are untouched, because `buf` isn't a complete word there.

        4. Letters at the end of words.
            ```vim
            :6s/t\>/T/g
            ```
            Result : `the caT saT on the maT`. Only `t` at the end of a word changes.

        5. Letters at the start of words. 
            ```vim
            :6s/\<./\u&/g
            ```
            - `\<.` finds any character that starts a word.
            - `&` in the replacement means **whatever was matched**.
            - `\u` means **make the next character uppercase**.
            - result : `The Cat Sat On The Mat`.

        6. start of line and end of line.
            ```vim
            :1,3s#^#// 
            :%s/$/;/
            ```
            - First command: `^` matches the empty spot at the start of each line, so `//` is inserted there. Lines 1 to 3 become C comments.
            - Second command: `$` matches the end, so `;` is appended to every line.
            - Here I used `#` as the delimiter instead of `/`. This is useful when the text to replace or find comtains `/`.
            - Without it you could end up writting: `1,3s/^/\//` which is hard to read.

3. Navigating with sidebar.               
   1. `:Lexplore` to open the file explorer in a vertical split on the left side of the window.
   2. `:Vexplore` to open the file explorer in a horizontal split on the right side of the window.
   3. `:Texplore` to open the file explorer in a horizontal split at the bottom of the window.
        To move between the file explorer and the main editing area, you can use the `ctrl+w` **THEN** `w` command, which cycles through the open windows in vim.\
        To close the file explorer, you can use the `:q` command while the file explorer window is active.

4. To switch between open files (buffers)
    1. `:bnext` to switch to the next buffer.
    2. `:bprev` to switch to the previous buffer.
    3. `:buffer filename` to switch to a specific buffer by name.
    4. `:ls` to list all open buffers and their numbers, then press `:buffer #` to switch to a buffer by its numbber.

5. to create and switch between windows (splits)
    1. `:new` to open a new window with an empty buffer.
    2. `:new filename` to open a new window with the specified file.
    3. `vnew` to open a new vertical split window with an empty buffer.
    4. `vnew filename` to open a new vertical split window with the specified file.
    5. `:split` to open a new horizontal split window with an empty buffer.
    6. `:split filename` to open a new horizontal split window with the specified file.
        - To move the position of the window.
            1. `ctrl + w` **THEN** `r` to swap positions of windows.
            2. `ctrl + w` **THEN** `H/J/K/L` to move the current window to the Far left/bottom/top/right. **use capital letters**
        - to switch bewteen open windows (splits)
            1. `ctrl + w` **THEN** `h` to move to the left window
            2. `ctrl + w` **THEN** `j` to move to the bottom window
            3. `ctrl + w` **THEN** `k` to move to the top window
            4. `ctrl + w` **THEN** `l` to move to the right window

6. to create and switch between tabs
    1. `:tabnew`to open a new tab with an empty buffer.
    2. `:tabnew filename` to open a new tab with the specific file.
    3. `:tabmove +1` to move the current tab one position to the right.
    4. `tabmove 0` to move current tab to the very first position.
    5. `gt` to go to the next tab.
    6. `gT` to go to the previous tab.
    7. `:tabn` to go to the next tab.
    8. `:tabfirst` to go to the first tab.
    9. `:tablast` to go to the last tab.
    10. `tabclose` while in the tab you want to close.

7. toggle cases.
    Change string case to uppercase or lowercase.
    1. `v` to enter visual mode **THEN** `u` on the selected text to make it lowercase
    2. `v` to enter visual mode **THEN** `U` on the selected text to make it uppercase


## shell commands
- The `:!` command allows you to execute external commands from within vim.
- The `:` and `!` mean different things:
  - `:` is used to execute vim commands.
    `:w` saves the current file.
  - `:!` is used to execute shell commands
    `!ls` lists the files in the current directory.

### usage.
1. executing a command.
   ```vim
   :!chmod +x %
   ```
   `%` represents the current filename.
   
2. Run a script
    ```vim
    :!./%
    " or
    :!./scriptname.sh
    ```
    
3. opening a terminal window
    ```vim
    terminal
    ```
4. running a command in the background
    ```vim
    :!command &
    ```
    `&` allows the task to run in the background.
    
5. open an interactive shell
    1. method 1
        ```vim
        :sh
        ```
        - now you are in a real shell prompt.
        - You should see a shell prompt **like sh-4.4$ or $**.
        - you can type:
            ```bash
            ls
            cat file
            id
            ```
        - when finished
            ```vim
            exit
            ```
        
    2. method 2
        ```vim
        :!bash -i
        ```
        - runs `bash` with `-i` ~~interactive~~ via `:!`.
        - This often gives you an interactive shell too.
        - useful when the `/bin/sh/` is to minimal.
        - use incase `:sh` doesn't work.

    3. method 3
        ```vim
        :set shell=/bin/bash
        ```
        - vim has an option shell that determines which shell is used to execute external commands.
        - makes vim use `/bin/bash` for `:!` and `:sh` and related operations.
        **if you want `:!` and `:sh` to use `bash` instead of `sh`, set `:set shell=/bin/bash`.

6. edit/open a file (and `:e!` to discard changes) 
    - `:e filename` opens (edits) filename in the buffer. ~~says open the file~~
    - `:e!` reloads the current file from disk and discards unsaved changes (useful to abandon edits). ~~says forget my edits and reload the disk copy~~

7. insert command output into the buffer
    - `:r !cmd` runs cmd and inserts its stdout into the current buffer at the cursor location. ~~says run this command and read its output into my file~~
    ```vim
    :r !date
    ```

8. saving files, writing via sudo
    - `:w` writes (saves) buffer to its current filename.
    - `:w newname` writes to newname.
    - `:w !sudo tee %` is a trick to write the file using sudo privileges by piping buffer to sudo tee which writes to % (current filename). Useful when you opened a system file read-only and need to save with elevated rights.
  
9. filter buffer/lines through external command.
    - `:%!cmd` pipes the entire buffer through cmd, replacing the buffer with cmd's stdout. Use to run the entire file through a program (sort, tr, sed) and replace it with the results.
    - `:10,20!sort` pipes lines 10-20 though sort and replaces that block's content with sorted output.
    ```vim
    " Uppercase entire file
    :%!tr '[:lower:]' '[:upper:]'

    " sort whole file
    :%!sort
    ```

10. the "sidebar"
    - Vim comes with a built-in file explorer called `Netrw`.
    - 
11. Navigating with sidebar.               
   1. `:Lexplore` to open the file explorer in a vertical split on the left side of the window.
   2. `:Vexplore` to open the file explorer in a horizontal split on the right side of the window.
   3. `:Texplore` to open the file explorer in a horizontal split at the bottom of the window.
        To move between the file explorer and the main editing area, you can use the `ctrl+w` **THEN** `w` command, which cycles through the open windows in vim.\
        To close the file explorer, you can use the `:q` command while the file explorer window is active.

12. To switch between open files (buffers)
    1. `:bnext` to switch to the next buffer.
    2. `:bprev` to switch to the previous buffer.
    3. `:buffer filename` to switch to a specific buffer by name.
    4. `:ls` to list all open buffers and their numbers, then press `:buffer "` to switch to a buffer by its numbber.

13. to create and switch between windows (splits)
    1. `:new` to open a new window with an empty buffer.
    2. `:new filename` to open a new window with the specified file.
    3. `vnew` to open a new vertical split window with an empty buffer.
    4. `vnew filename` to open a new vertical split window with the specified file.
    5. `:split` to open a new horizontal split window with an empty buffer.
    6. `:split filename` to open a new horizontal split window with the specified file.
        - To move the position of the window.
            1. `ctrl + w` **THEN** `r` to swap positions of windows.
            2. `ctrl + w` **THEN** `H/J/K/L` to move the current window to the Far left/bottom/top/right. **use capital letters**
        - to switch bewteen open windows (splits)
            1. `ctrl + w` **THEN** `h` to move to the left window
            2. `ctrl + w` **THEN** `j` to move to the bottom window
            3. `ctrl + w` **THEN** `k` to move to the top window
            4. `ctrl + w` **THEN** `l` to move to the right window

14. to create and switch between tabs
    1. `:tabnew`to open a new tab with an empty buffer.
    2. `:tabnew filename` to open a new tab with the specific file.
    3. `:tabmove +1` to move the current tab one position to the right.
    4. `tabmove 0` to move current tab to the very first position.
    5. `gt` to go to the next tab.
    6. `gT` to go to the previous tab.
    7. `:tabn` to go to the next tab.
    8. `:tabfirst` to go to the first tab.
    9. `:tablast` to go to the last tab.
    10. `tabclose` while in the tab you want to close.

15. saving sessions.
    vim allows you to save your current editing session, including open files, window layouts and other settings so that you can easily restore it later.
    ```vim
    :mksession filename.vim "saves the current session to a file named filename.vim
    :mksession! filename.vim "saves the session and overwrites the file if it already exists.
    ```
    - the ! allows you to overwrite an existing session file without prompting for confirmation.
    - This can be useful if you want to quickly update your session file with the latest changes without having to confirm each time.
    ```vim
    " To restore a saved session, you can use the `:source` command followed by the session file name.
    :source filename.vim "restores the session saved in filename.vim, reopening all files and windows as they were when you saved the session.

    " To open vim with the saved session.
    vim -S filename.vim "starts vim and automatically sources the session file, restoring your previous editing environment right away.
    ```
    `-S` is a shortcut for `--session`, which tells vim to load the specified session file on startup.

16. seeig the last changes done to a file
    - vim has a feature called the `change list` that keeps track of the locations of recent changes made to a file.     
        - `g;` to jump to the location of the last change made in the file.
        - `g,` to jump to the location of the previous change before that.
            - this can be helpful for quickly navigating back to recent edits, expecially if you made multiple changes and want to review them or continue editing from those points.
      
    - To see the list of all changes, you can use the `:changes` comand, which displays a list of recent changes along with their line numbers and timestamps.
        - `:changes` shows a list of recent changes in the file, allowing you to see where and when each change was made.
            - this can be useful for tracking your editing history and quickly jumping to specific changes using `g;` and `g,` commands.

17. seeing if the original file has been modified by another program.
    - vim has a feature that detects if the file you're editing has been modified by another program since you opened it.
    - if you try to save changes to a file that has been modifed externally, vim will display a warning message like `E37: No write since last change (add ! to override)` and prevent you from overwriting the changes made by the other program.
      - This is a safety feature to prevent accidental data loss by overwriting changes made by other programs without your knowledge.
    - To override this warning and force vim to save your changes, you can add an exclamation mark `!` to the write command.
      - `:w!` forces vim to save your changes even if the file has been modified externally, allowing you to overwrite the changes made by the other program.
        - Use with caution, as it can lead to data loss if you're not aware of the external modifcations.

18. configuration of vim
    - The `:set` command allows you to configure various options in vim.
    - To set the same configuration to all the:
    ```vim
    " windows
    :windo set <command>
     
    " Tabs
    :tabdo set <command>

    " Every file (buffer) you have loaded.
    :bufdo set <command> 
    ```

    - You can use it to enable or disable features, change the behavior of vim, and customize your editing experience.
    ```vim
    " makes tab look like 4 spaces. Difference between this and expandtab is that this only changes the visual representation of tabs, while expandtab actually converts tabs to spaces in the file.
    :set tabstop=4

    " convert tab key into actual spaces. This can be helpful for maintaining consistent indentation, especially in programming languages where indentation is significant.
    :set expandtab 

    " disable the conversion of tabs to spaces, allowing you to use actual tab characters for indentation. This can be helpful if you prefer using tabs for indentation or if you're working on a project that requires the use of tabs.
    :set noexpandtab

    " enabling syntax highlighting.
    :syntax on

    " disabling syntax highlighting.
    :syntax off
    
    " enabling line numbers.
    :set number

    " disabling line numbers.
    :set nonumber

    " enabling relative line numbers. This allows you to see the line numbers relative to the current line, which can be helpful for navigation and editing.
    :set relativenumber
        
        " You can use relative line numbers to move a specific number of lines up or down.
            press 5j to move down 5 lines
                    " OR
            press 3k to move up 3 lines
    
    " disabling relative line numbers.
    :set norelativenumber

    " enabling auto-indentation. This makes vim automatically indent new lines to match the indentation of the previous line, which can be helpful for writing code.
    :set autoindent

    " disabling auto-indentation.
    :set noautoindent

    " enabling syntax-based indentation. This allows vim to automatically indent lines based on the syntax of the file, which can be helpful for writing code in languages with complex indentation rules.
    :set smartindent

    " disabling syntax-based indentation.
    :set nosmartindent

    " enabling line wrapping. This allows long lines to wrap onto the next line, which can be helpful for readability.
    :set wrap

    " disabling line wrapping. This keeps long lines on a single line, which can be helpful for editing code or working with files that have long lines.
    :set nowrap

    " enabling search highlighting. This highlights all occurrences of the search pattern in the file, which can be helpful for finding and editing specific text.
    :set hlsearch

    " disabling search highlighting. This turns off the highlighting of search matches, which can be helpful if you find it distracting.
    :set nohlsearch

    " enabling incremental search. This allows you to see search matches as you type the search pattern, which can be helpful for finding the right match quickly.
    :set incsearch

    " disabling incremental search. This turns off the incremental search feature, which can be helpful if you find it distracting.
    :set noincsearch

    " enabling case-insensitive search. This allows you to search for text without worrying about case, which can be helpful for finding matches regardless of capitalization.
    :set ignorecase

    " disabling case-insensitive search. This makes searches case-sensitive, which can be helpful if you want to find matches that exactly match the case of your search pattern.
    :set noignorecase

    " enabling smart case search. This makes searches case-sensitive only if the search pattern contains uppercase letters, which can be helpful for finding matches that are more specific.
    :set smartcase  

    " disabling smart case search. This makes searches case-sensitive regardless of the presence of uppercase letters in the search pattern, which can be helpful if you want to enforce case sensitivity in all searches.
    :set nosmartcase

    " enabling mouse support. This allows you to use the mouse for various actions in vim, such as clicking to move the cursor, selecting text, and resizing windows, which can be helpful for users who prefer using the mouse for certain tasks.
    :set mouse=a

    " disabling mouse support. This turns off mouse support in vim, which can be helpful for users who prefer to use the keyboard for all interactions. 
    :set mouse=

    " enabling line highlighting. This highlights the current line, which can be helpful for keeping track of your position in the file.
    :set cursorline

    " disabling line highlighting. This turns off the highlighting of the current line, which can be helpful if you find it distracting.
    :set nocursorline   

    " enabling column highlighting. This highlights the current column, which can be helpful for keeping track of your position in the file, especially when working with wide files or code.
    :set cursorcolumn

    " disabling column highlighting. This turns off the highlighting of the current column, which can be helpful if you find it distracting.
    :set nocursorcolumn
   ''' 
