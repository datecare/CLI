# CLI

This project is an emulation of a simple **Command Line Interpreter (CLI)**, designed and implemented using **Object-Oriented Programming (OOP)** principles. It supports basic file operations, text manipulation, and powerful shell features like I/O redirection and piping.

Commands use the following syntax: [^1]

```
command [-opt] [argument] 
```

---

## Available Commands and Options

1. **echo [argument]**  
   Returns `[argument]`

2. **prompt argument**  
   Changes the CLI's prompt symbol into `argument`

3. **time**  
   Returns the current time

4. **date**  
   Returns the current date

5. **touch filename**  
   Creates `filename` if it does not already exist

6. **truncate filename**  
   Clears the contents of `filename`

7. **rm filename**  
   Deletes `filename`

8. **wc -opt [argument]**
   - `wc -w` → counts words in `[argument]`
   - `wc -c` → counts characters in `[argument]`

9. **tr [argument] what [with]**  
   Replaces occurrences of `what` in `[argument]` with `[with]`

10. **head -ncount [argument]**  
    Extracts the first `count` lines from `[argument]`

11. **batch [argument]**  
    Executes `[argument]`

---

## Input Methods

Some commands support up to **three methods of input**:

1. **Direct input in quotation marks**
2. **Filename** (no quotation marks)
3. **No argument** → multiline input until EOF  
   - CTRL + Z on Windows  
   - CTRL + D on Unix-like systems

---

## Input and Output Redirection

- **Input Redirection:** `<`  
- **Output Redirection:** `>`  
- **Append Output:** `>>`

### Examples

```sh
echo "abc" > output.txt
echo < input.txt
```

---

## Pipelines

Pipelines are supported using the `|` token.

### Example

```sh
time | tr ":" "." | wc -c > time.txt
```

Explanation:

- `time` is evaluated  
- its output is passed to `tr`  
- the result is used as input for `wc`

---

[^1]: `[]` represent optional tokens that may be omitted.
