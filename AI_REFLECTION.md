---

### 4. `AI_REFLECTION.md`

```markdown
# AI Reflection — Lab 6

* **Tools used:** I used Gemini to review my initial program logic, verify my C-string comparison syntax, and double-check boundary conditions for the BMI categories.
* **One decision:** When planning `color_mixer.cpp`, I considered writing separate `if` checks for each of the three identical pairs (`red`/`red`, `blue`/`blue`, `yellow`/`yellow`). After reviewing the structure, I decided to validate both inputs upfront with boolean flags (`first_valid` and `second_valid`) and then use a single `strcmp(first_color, second_color) == 0` check for identical colors. This cut down repetitive conditions while ensuring invalid matching inputs like `orange` and `orange` were still rejected first.
* **Checking your work:** I compiled both files with `g++ -std=c++17 -Wall -Wextra` to confirm zero compiler warnings, then tested every table case plus boundary inputs. Specifically, I checked `100` lbs and `70` in by hand (`100 * 703.0 / 4900 = 14.3469...`, which formats to `14.35`) and tested reversed inputs (`blue` then `red`) and invalid positions (`orange` first vs. `orange` second) in `color_mixer.cpp`.
* **Learning:** I can now independently use `setw` with fixed-size `char` arrays and `strcmp` to safely read and compare C-strings without buffer overflows or pointer-comparison bugs. I still want more practice structuring complex multi-branch boolean expressions cleanly so they stay easy to trace during debugging.
