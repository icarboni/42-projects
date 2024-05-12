#  42 Minishell by [icarboni](https://github.com/icarboni) and [lguisado](https://github.com/Luisgb98)
Minishell is a simple shell implementation in C language that mimics the behavior of the bash shell. It is a project of the 42 school.

## Content check list

| Category   | Module      | Function               | Requirement                                                                                              | Status |
|------------|-------------|------------------------|----------------------------------------------------------------------------------------------------------|--------|
| Frontend   | Lexer       | Tokenizing             | Tokenized user input into token list.                                                                    | ❌      |
|            |             |                        | Support the `PIPE` character `\|`.                                                                       | ❌      |
|            |             |                        | Support logical `AND` `&&`.                                                                              | ❌      |
|            |             |                        | Support logical `OR` `\|\|`.                                                                             | ❌      |
|            |             |                        | Support left and right brackets `()` for `SUBSHELL`.                                                     | ❌      |
|            |             |                        | Support `WORD` representing basic words.                                                                 | ❌      |
|            |             |                        | Support `ASSIGNMENT_WORD` `=` for variable assignments.                                                   | ❌      |
| Frontend   | Parser      | Syntax Analysis        | Analyze syntax of token list and report syntax errors based on Shift-Reduce algorithm with predefined grammar rules and then output as command table list. | ❌      |
| Frontend   | Expander    | Brace Expansion        | Perform brace expansion to generate multiple strings based on expressions enclosed in braces `{}`.      | ❌      |
|            |             | Tilde Expansion        | Perform tilde expansion to replace `~` with the current user's home directory path.                      | ❌      |
|            |             | Parameter Expansion    | Perform parameter expansion to replace variables and special parameters in a string.                     | ❌      |
|            |             | Command Substitution   | Perform command substitution to replace command output in a string.                                      | ❌      |
|            |             | Arithmetic Expansion   | Perform arithmetic expansion to evaluate mathematical expressions enclosed in `$(())`.                    | ❌      |
|            |             | Process Substitution   | Perform process substitution to use the output of a command as a file or input to another command.        | ❌      |
|            |             | Word Splitting         | Perform word splitting to split a string into separate words based on spaces, tabs, and newlines.        | ❌      |
|            |             | Wildcard Expansion     | Perform filename expansion (globbing) to generate filenames matching a specified pattern.                | ❌      |
|            |             | Quote Removal          | Remove quotes from strings to interpret them as literal values.                                           | ❌      |
| Backend    | Builtins    | cd                     | Implement `cd` with only a relative or absolute path.                                                    | ❌      |
|            |             | echo                   | Implement `echo` with option `-n`.                                                                      | ❌      |
|            |             | env                    | Implement `env` with no options or arguments.                                                            | ❌      |
|            |             | exit                   | Implement `exit` with no options.                                                                        | ❌      |
|            |             | export                 | Implement `export` with no options.                                                                      | ❌      |
|            |             | pwd                    | Implement `pwd` with no options.                                                                         | ❌      |
|            |             | unset                  | Implement `unset` with no options.                                                                       | ❌      |
| Backend    | Redirection | IO Redirection         | Redirected `STDIN` with input redirection by `<` operator.                                              | ❌      |
|            |             |                        | Redirected `HEREDOC` with input redirection by `<<` operator.                                             | ❌      |
|            |             |                        | Redirected `STDOUT` with output redirection by `>` operator.                                              | ❌      |
|            |             |                        | Redirected `STDOUT` append with output redirection by `>>` operator.                                      | ❌      |
|            |             | Subsell Redirection    | Implement redirections and pipes (\| character).                                                         | ❌      |
|            |             | Pipe Redirection       | Redirected `STDIN`/`STDOUT` by `pipe()`.                                                                 | ❌      |
| Cross-end  | Signal      | Signal Handling        | Handled `ctrl-C` as `SIGINT` as bash behavior.                                                           | ❌      |
|            |             |                        | Handled `ctrl-D` as `EOF` as bash behavior.                                                              | ❌      |
|            |             |                        | Handled `ctrl-\\` as `SIGQUIT` as bash behavior.                                                         | ❌      |
|            |             | Exception Handling     | Ignored `SIGPIPE` in internal process and set it back as default in external commands sub-process.       | ❌      |
|            |             |                        | Used `SIGABRT` and `SIGTERM` to raise internal critical error to all related process and handle it depends on scenario.       | ❌      |


> **Note**  
> This project has no bonus

## Installation

1. Clone the repository
```bash
git clone #REPO_URL
```

2. Change directory to the project
```bash
cd minishell
```

3. Compile the project
```bash
make
```

4. Run the project
```bash
./minishell
```