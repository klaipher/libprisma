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
- Upstream: no. A build that uses it defines `BOOST_REGEX_MAX_BLOCKS=1536`.

### Apple glue
- What: `apple/Syntaxer.{h,mm}`, one Objective-C++ highlighter for iOS and macOS (replaces the two copies).
- Where: `apple/`.
- Upstream: no (Apple-only).

### Grammar generation
- What: `PRISMA_JOIN_ALIASES=1 npm start` writes every Prism alias into the alias field, space-separated. Default
  output is unchanged.
- Where: `generate.js`.
- Upstream: no.
