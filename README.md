<img alt="Icon" src="https://github.com/adan-lang/ADAN/blob/main/assets/adan.png" width="170" align="left">

<div align="left">
   <h3>The ADAN Programming Language</h3>
   <p>
      Beginner friendly, general purposed language with inferred typing<br>
      and no manual memory managing.
   </p>

   <img alt="Version" src="https://img.shields.io/badge/version-1.0.0-blue">
   <img alt="Latest Release" src="https://img.shields.io/github/v/release/transicle/adan">
   <a href="https://docs.adan.sh"><img alt="Docs" src="https://img.shields.io/badge/docs-docs.adan.sh-blue"></a>
</div>

<br>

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