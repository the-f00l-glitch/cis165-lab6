# CIS-165 Lab 6: BMI and Color Mixer

Two standalone C++17 programs demonstrating input validation, conditional branching, floating-point formatting, and bounded C-string comparison.

---

## How to Compile and Run

### Option 1: Terminal (`g++`)
Compile and run each source file separately with C++17 and warnings enabled:

```bash
g++ -std=c++17 -Wall -Wextra bmi.cpp -o bmi
./bmi

g++ -std=c++17 -Wall -Wextra color_mixer.cpp -o color_mixer
./color_mixer
```

### Option 2: OnlineGDB
1. Open one `.cpp` file at a time in OnlineGDB (do not combine both `main()` functions in one project).
2. Select **C++17** from the language menu in the top-right corner.
3. Click **Run** and enter test values in the bottom console.
4. Download each tested `.cpp` file before uploading it to GitHub.

---

## Program Plans

### 1. Body Mass Index (`bmi.cpp`)
* **Inputs:** `weight` (pounds) and `height` (inches), stored as `double`.
* **Named Constants:** `BMI_CONVERSION_FACTOR = 703.0`, `UNDERWEIGHT_LIMIT = 18.5`, `OPTIMAL_LIMIT = 25.0`.
* **Validation:** Reject nonpositive inputs (`weight <= 0.0 || height <= 0.0`) with an error message and exit before computing BMI.
* **Calculation:** Store the unrounded result in `bmi = weight * BMI_CONVERSION_FACTOR / (height * height);`.
* **Output & Classification:** Classify using the unrounded `bmi` (`< 18.5` Underweight, `<= 25.0` Optimal weight, else Overweight), and print `bmi` formatted with `fixed` and `setprecision(2)`.
* **Planned Tests:** Standard underweight, optimal, and overweight cases, zero height, negative weight, and a lower-boundary check at `18.5`.

### 2. Color Mixer (`color_mixer.cpp`)
* **Inputs:** `first_color` and `second_color`, stored in `char` arrays sized with `const int COLOR_SIZE = 20` and read using `cin >> setw(COLOR_SIZE)` to reserve space for the null terminator (`\0`).
* **Validation:** Use `strcmp` from `<cstring>` to confirm both inputs equal `"red"`, `"blue"`, or `"yellow"`. Display an error and exit early if either input is invalid.
* **Branching Logic:**
  1. Identical valid inputs (`strcmp(first_color, second_color) == 0`) print that primary color.
  2. `red` and `blue` (either order) print `purple`.
  3. `red` and `yellow` (either order) print `orange`.
  4. `blue` and `yellow` (either order) print `green`.
* **Planned Tests:** All three secondary combinations, reversed input order, identical primary inputs, invalid color in position 1, invalid color in position 2, and uppercase input rejection.

---

## Test Records

### BMI Program (`bmi.cpp`)

| Program / Test | Inputs (`weight`, `height`) | Expected Result | Actual Result | Match or Correction |
| :--- | :--- | :--- | :--- | :--- |
| BMI — Underweight | `100`, `70` | `14.35` — Underweight | `BMI: 14.35 - Underweight` | Match |
| BMI — Optimal | `150`, `70` | `21.52` — Optimal weight | `BMI: 21.52 - Optimal weight` | Match |
| BMI — Overweight | `200`, `70` | `28.69` — Overweight | `BMI: 28.69 - Overweight` | Match |
| BMI — Zero Height | `150`, `0` | Error: weight and height must be positive. | `Error: weight and height must be positive.` | Match |
| BMI — Negative Weight | `-150`, `70` | Error: weight and height must be positive. | `Error: weight and height must be positive.` | Match |
| **BMI — Extra Test (Lower Endpoint)** | `128.9474`, `70` | `18.50` — Optimal weight | `BMI: 18.50 - Optimal weight` | Match — confirms `18.5` is included in Optimal weight rather than Underweight. |

**Why 18.5 and 25.0 belong in the Optimal category:**
The problem rules define optimal weight as the closed interval $[18.5, 25.0]$, including both endpoints. Using `bmi < 18.5` for Underweight excludes `18.5` from the lower category, and using `bmi <= 25.0` for Optimal weight captures `18.5` through `25.0` inclusive while leaving anything strictly greater than `25.0` for Overweight.

### Color Mixer Program (`color_mixer.cpp`)

| Program / Test | Inputs (`first_color`, `second_color`) | Expected Result | Actual Result | Match or Correction |
| :--- | :--- | :--- | :--- | :--- |
| Color Mixer — Red + Blue | `red`, `blue` | `purple` | `Resulting color: purple` | Match |
| Color Mixer — Red + Yellow | `red`, `yellow` | `orange` | `Resulting color: orange` | Match |
| Color Mixer — Blue + Yellow | `blue`, `yellow` | `green` | `Resulting color: green` | Match |
| Color Mixer — Reversed Order | `blue`, `red` | `purple` | `Resulting color: purple` | Match |
| Color Mixer — Same Primary | `red`, `red` | `red` | `Resulting color: red` | Match |
| Color Mixer — Invalid 1st | `orange`, `blue` | Error: enter red, blue, or yellow. | `Error: enter red, blue, or yellow.` | Match |
| Color Mixer — Invalid 2nd | `red`, `orange` | Error: enter red, blue, or yellow. | `Error: enter red, blue, or yellow.` | Match |
| **Color Mixer — Extra Test (Uppercase)** | `Red`, `blue` | Error: enter red, blue, or yellow. | `Error: enter red, blue, or yellow.` | Match — confirms case-sensitive lowercase validation works as specified. |

---

## Code Explanations

1. **How does the BMI formula use pounds and inches? Why is `height * height` needed?**
   Metric BMI is weight in kilograms divided by height in meters squared ($\text{kg}/\text{m}^2$). Multiplying by `703.0` converts imperial pounds and inches into the equivalent metric ratio. Because C++ has no exponent operator (`^` performs bitwise XOR), `height * height` is used to square the height.

2. **How do your conditions handle exactly 18.5 and exactly 25.0? Does the order of your conditions matter? Explain how your conditions avoid gaps and handle both endpoints.**
   The `if / else if / else` structure checks `bmi < 18.5` first, `bmi <= 25.0` second, and `else` last. Order is essential: `bmi <= 25.0` works as a lower-and-upper-bounded range only because values below `18.5` were already filtered out by the first `if`. Using strict `<` followed by inclusive `<=` covers every possible `double` value with zero gaps and puts both endpoints in Optimal weight.

3. **Why do you check weight and height before calculating BMI?**
   If `height` is `0`, evaluating `weight * 703.0 / (height * height)` divides by zero, producing `inf` or `nan`. Checking `weight <= 0.0 || height <= 0.0` before the formula catches invalid input and exits cleanly.

4. **Why do you classify the unrounded BMI and round only its displayed value?**
   Rounding before classification could push an unrounded `18.497` (Underweight) up to `18.50` (Optimal) or round `25.003` (Overweight) down to `25.00` (Optimal). Applying `fixed` and `setprecision(2)` to `cout` formats the printed text without altering the underlying `double` precision.

5. **What does `strcmp` return for equal text? Why is `==` not the correct comparison for character-array contents?**
   `strcmp` returns `0` when two null-terminated character arrays contain identical characters. Using `==` on two `char` arrays compares their starting memory addresses rather than their text contents, which is always false for two separate arrays.

6. **How do you make each mixture work in either input order and handle two identical primary colors?**
   After validating both inputs, `strcmp(first_color, second_color) == 0` handles all three identical-color pairs in one branch. Each secondary color branch then uses `||` to check both permutations (for example, `red` then `blue`, or `blue` then `red`).

7. **How do you check for an invalid color in either input position?**
   Two boolean variables (`first_valid` and `second_valid`) check whether `first_color` and `second_color` each match one of the three valid strings. If `!first_valid || !second_valid` is true, the program displays an error message and exits before checking any color mixes.

8. **How do named constants and result variables make your programs easier to read and check?**
   Named constants (`BMI_CONVERSION_FACTOR`, `UNDERWEIGHT_LIMIT`, `OPTIMAL_LIMIT`, `COLOR_SIZE`) give clear meaning to fixed values and prevent accidental edits. Storing the formula output in `bmi` keeps arithmetic separate from output statements and lets the exact same value be tested across multiple branches.
