<img alt="Icon" src="https://github.com/adan-lang/ADAN/blob/main/assets/adan.png" width="170" align="left">

<div align="left">
   <h3>The ADAN Programming Language</h3>
   <p>
      Beginner friendly, general purposed language with inferred typing<br>
      and no manual memory managing.
   </p>

   <img alt="Version" src="https://img.shields.io/badge/version-1.3.1-blue">
   <img alt="Latest Release" src="https://img.shields.io/github/v/release/transicle/adan">
   <a href="https://docs.adan.sh"><img alt="Docs" src="https://img.shields.io/badge/docs-docs.adan.sh-blue"></a>
</div>

<br>

### AI Usage in ADAN's Source

In ADAN's source code, significant compiler code made using AI is marked using `// made using AI`. Generative AI is used
for less important things, such as automating tedious work, tests, and code that can be done perfectly and efficiently
using AI. Code that I personally find significant (such as the back-end) is not made using AI.

AI is also used for identifying edge-cases and issues before they occur, to try and resolve them quicker.

---

### Quick Sample

```adn
local codes = [72, 101, 108, 108, 111]

function sum -> (codes) {
    local acc = 0
    for code in codes {
        acc += code
    }

    <- acc % 256
}

print <- (`Sum ${sum <- (codes)}`)
```