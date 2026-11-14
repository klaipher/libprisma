# How this libprisma differs from Telegram's

Upstream: https://github.com/TelegramMessenger/libprisma. Base: 94640c6 ("Update grammars"). Ours: branch `nanogram`,
used by Nanogram for iOS, macOS and Android. History: [CHANGELOG.md](CHANGELOG.md).

### Bounded tokenizing
- What: every regex search is charged per move (24 million moves at most) and throws when it runs out; a search that
  gives up finds nothing, and after two such failures the tokenizing stops with the tokens found so far. A repeat-count
  specialization keeps nested repeats from going cubic. Grammar and pattern pointers hold the tree weakly.
  `tokenize()` can report its work (`TokenizeStats`) and take its own limits (`TokenizeLimits`), next to upstream's
  per-byte search budget and depth cap, which stay.
- Where: `libprisma/Highlight.h`, `libprisma/Highlight.cpp`, `libprisma/SyntaxHighlighter.{h,cpp}`.
- Upstream: no. The CMake target defines `BOOST_REGEX_MAX_BLOCKS=1536` (PUBLIC). Builds that do not use CMake (iOS BUILD
  copts, macOS CodeSyntax target) must define it too, or long code blocks are highlighted less.

### Apple glue
- Note: the header has no nullability annotations, like both originals, so Swift keeps importing the initializers and `syntax:` as implicitly unwrapped.
- What: `apple/Syntaxer.{h,mm}`, one Objective-C++ highlighter for iOS and macOS (replaces the two copies).
- Where: `apple/`.
- Upstream: no (Apple-only).

### Grammar generation
- What: `PRISMA_JOIN_ALIASES=1 npm start` writes every Prism alias into the alias field, space-separated. Default
  output is unchanged. Android's `generate_prisma_grammars.sh` does NOT set the variable yet (it runs plain `npm start`):
  the Android integrator must run it with `PRISMA_JOIN_ALIASES=1`, and the regenerated `assets/grammars.dat` must equal
  the current one, or `PrismaTokenStyles` loses the extra CSS classes. (Commit 582628c says the script sets it; that was wrong.)
- Where: `generate.js`.
- Upstream: no.
