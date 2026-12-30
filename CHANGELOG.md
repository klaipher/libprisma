# libprisma (Nanogram fork) changelog

Branch `nanogram`, shared by Nanogram for iOS, macOS and Android. Base: Telegram's 94640c6. Newest first.

## Unreleased

- `apple/Syntaxer.h` has nullability (2026-12-30): `-init` and `syntax:` can be nil, everything else cannot, so Swift sees `Syntaxer?` and `NSAttributedString?` instead of implicitly unwrapped values. `SyntaxterTheme`'s initializers never return nil but stay unspecified, so a client that binds their result with `if let` still compiles.

- `Highlight.h`: a `^` in a pattern without the `m` flag no longer matches where a later greedy search starts. Boost
  compiles that `^` to the start of the buffer, which `match_prev_avail` does not change; the search now passes
  `match_not_bob` too. `""""` in Bash gave two strings where Prism gives one, and a string after an empty one could turn
  the highlighting around for the rest of the text. Compared with Prism (`tools/check-prism.js`) on 18 texts: 90 of the
  language results differed before, in 42 languages (Bash, DOT, AWK, JSON, Go, Java, C#, Perl among them), none does now.
- Merged Telegram's 4ecbce0 (2026-12-26, r1226; nine commits, no conflicts): Prism's grammars are taken unchanged, with every language (`grammars.dat` regenerated; the rewrites dropped were for java.util.regex only), and a Rust engine with a C interface is added in `rust/`. Our apps still build the C++ engine in `libprisma/`; nothing of `rust/` is compiled.

- Merged Telegram's eabb829 (opt-in `PRISMA_HIGHLIGHT_TIMEOUT_MS` and `PRISMA_PROPAGATE_HIGHLIGHT_FAILURE` in `SyntaxHighlighter.cpp`) taking our side of the conflict: we have no wall-clock timeout; the search budget and `TokenizeStats` (`budgetExhausted`, `depthLimited`, `interrupted`, `searchesFailed`) are the failure signal. Telegram's macros are not defined here.
- `TokenizeStats` reports `searchesFailed` (searches that threw and found nothing) and `interrupted` (an exception stopped a text's tokenizing early), so a host can treat anything short of a full highlight as a failure. Nanogram for macOS's code highlight service does, as Telegram's macOS `PRISMA_PROPAGATE_HIGHLIGHT_FAILURE` (eabb829) does with exceptions; iOS and Android ignore the new fields.
- `apple/Syntaxer.mm`: `syntax:` returns nil when the code or language has no UTF-8 form (a lone surrogate) instead of building a `std::string` from NULL. Telegram-iOS 13.5's edit to its vendored copy.
- CMake: the `prisma` target defines `BOOST_REGEX_MAX_BLOCKS=1536`.
- `apple/Syntaxer.h`: no nullability annotations (as both originals), so Swift callers compile unchanged.
- `apple/Syntaxer.{h,mm}`: one iOS and macOS highlighter glue, with both theme and init variants.
- `generate.js`: `PRISMA_JOIN_ALIASES=1` writes all aliases; the default is unchanged.
- Searches give up after two budget overruns and stop the tokenizing; the embedded-language pass cannot throw.
- Each regex search is bounded by a move budget; grammar and pattern pointers do not outlive the tree.
- `tokenize()` can report `TokenizeStats` and take `TokenizeLimits`.
