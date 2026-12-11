# bing-lang
Friendly programming language written in C++ that focuses on a clean and simple to use syntax.

## Constants and Variables
Constants are declared using the **val** keyword and variables with the **var** keyword.

```
var name = "Shawn Lee"
var country = "China"
var children = 0
var is_married = false

val planet = "Earth"
val pi = 3.1416
```

## String Injection
Constants and variables can be easily interpolated within an string by preceding them with the '#' character.

```
val name = "Augustus"
val empire = "Roman"

println("#name was the first emperor of the #empire Empire")

val planet = "Earth"
val diameter = 12714
val message = "#planet has a diameter of #diameter kilometres"
```

## Functions
Functions are declared using the **fn** keyword. Parameters are declared by providing their name followed by their type. **Using commas to separate parameters are optional** and **parenthesis are optional if the function does not have parameters**.

When calling a function, commas are optional as well.

```
fn print {
  println("This is a random print, doesn't do much but it's honest work.")
}

fn greet(name str, from str) {
  println("Greetings from #from, #name.")
}

fn get_message(
  name str
  country str
  children int
  is_married bool
) {
  val message = "#name lives in #country and is married? #is_married"
  println("Return Statement not implemented yet, so we cannot return the message.")
}

greet("Shawn Lee", "China")
get_message(
  "Shawn Lee"
  "China"
  0
  false
)
```

## Structs
Structs are declared using the **struct** keyword followed by their name. Fields of a struct are composed of an identifier followed by its type separated by whitespace. **Using commas to separate fields is optional** as whitespace is enough.

```
struct Country { name str, continent str }

struct Person {
  name str
  country Country
  children int
  height float
  is_married bool
}
```

## Conditional
The if statement is marked with the **if** keyword followed by its condition which must be an expression. **The condition does not required to be wrapped in parenthesis**.

```
val is_married = false

if is_married {
  println("That is so sweet!")
}

if false {
  println("This will never run!")
}
```

