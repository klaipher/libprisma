# How this libprisma differs from Telegram's

Upstream: https://github.com/TelegramMessenger/libprisma. Base: 94640c6 ("Update grammars"), upstream merged up to 4ecbce0 (2026-12-26). Ours: branch `nanogram`,
used by Nanogram for iOS, macOS and Android. History: [CHANGELOG.md](CHANGELOG.md).

### Bounded tokenizing
- What: every regex search is charged per move (24 million moves at most) and throws when it runs out; a search that
  gives up finds nothing, and after two such failures the tokenizing stops with the tokens found so far. A repeat-count
  specialization keeps nested repeats from going cubic. Grammar and pattern pointers hold the tree weakly.
  `tokenize()` can report its work (`TokenizeStats`) and take its own limits (`TokenizeLimits`), next to upstream's
  per-byte search budget and depth cap, which stay.
- Note: Telegram's macOS build (eabb829) adds `PRISMA_HIGHLIGHT_TIMEOUT_MS` and `PRISMA_PROPAGATE_HIGHLIGHT_FAILURE`,
  which make a timeout, the depth cap or a failed search throw out of `tokenize()`. This fork has no wall-clock timeout
  and keeps `tokenize()` non-throwing; `TokenizeStats` reports the same events instead (`depthLimited`,
  `budgetExhausted`, `searchesFailed`, `interrupted`), and the macOS highlight service fails on any of them.
- Where: `libprisma/Highlight.h`, `libprisma/Highlight.cpp`, `libprisma/SyntaxHighlighter.{h,cpp}`.
- Upstream: no. The CMake target defines `BOOST_REGEX_MAX_BLOCKS=1536` (PUBLIC). Builds that do not use CMake (iOS BUILD
  copts, macOS CodeSyntax target) must define it too, or long code blocks are highlighted less.

### The start of the text in later searches
- What: a greedy search that starts after the beginning of the text also passes `match_not_bob`, so `^` without the `m`
  flag matches at the start of the text only, as in JavaScript.
- Where: `libprisma/Highlight.h`, `Pattern::search`.
- Upstream: no (the same fault is in 4ecbce0).

### Apple glue
- Note: the header is annotated: `-init` and `syntax:` are nullable, the theme's initializers are unspecified, the rest is non-null (Swift sees plain and optional types).
- What: `apple/Syntaxer.{h,mm}`, one Objective-C++ highlighter for iOS and macOS (replaces the two copies).
- What: `syntax:` returns nil when the code or the language has no UTF-8 form (a lone surrogate), where it used to
  build a `std::string` from NULL. Swift callers must not force-unwrap the result.
- Where: `apple/`.
- Upstream: no (Apple-only).

### Grammar generation
- What: `PRISMA_JOIN_ALIASES=1 npm start` writes every Prism alias into the alias field, space-separated. Default
  output is unchanged. The Nanogram Android build sets the variable in its `generate_prisma_grammars.sh`; the regenerated
  `assets/grammars.dat` must equal the committed one, or `PrismaTokenStyles` loses the extra CSS classes.
- Where: `generate.js`.
- Upstream: no.
