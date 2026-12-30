// One Objective-C++ glue for iOS and macOS: highlights code with libprisma and returns an
// NSAttributedString. Compiled by both Nanogram apps from this file.

#import <Foundation/Foundation.h>
#import <TargetConditionals.h>

#if TARGET_OS_OSX
#import <Cocoa/Cocoa.h>
typedef NSColor SyntaxerColor;
typedef NSFont SyntaxerFont;
#else
#import <UIKit/UIKit.h>
typedef UIColor SyntaxerColor;
typedef UIFont SyntaxerFont;
#endif

// Nullability says what can be nil: `-init` (grammars.dat missing) and `syntax:` (no UTF-8 form). Everything else is
// non-null, so Swift sees plain and optional types, not implicitly unwrapped ones. Only the theme's initializers stay
// unspecified: they never return nil, but a client binds their result with `if let`, which a non-null one refuses.

NS_ASSUME_NONNULL_BEGIN

@interface SyntaxterTheme : NSObject
@property (nonatomic, assign) BOOL dark;
@property (nonatomic, strong) SyntaxerColor *textColor;
@property (nonatomic, strong) SyntaxerFont *textFont;
@property (nonatomic, strong) SyntaxerFont *italicFont;
@property (nonatomic, strong) SyntaxerFont *mediumFont;
// Token colours by Prism type or alias. Nil uses the built-in light or dark palette, by `dark`.
@property (nonatomic, strong) NSDictionary<NSString *, SyntaxerColor *> * _Nullable colors;
// The built-in palettes (iOS).
-(null_unspecified instancetype)initWithDark:(BOOL)dark textColor:(SyntaxerColor *)textColor textFont:(SyntaxerFont *)textFont italicFont:(SyntaxerFont *)italicFont mediumFont:(SyntaxerFont *)mediumFont;
// The caller's palette (macOS).
-(null_unspecified instancetype)initWithDark:(BOOL)dark textColor:(SyntaxerColor *)textColor textFont:(SyntaxerFont *)textFont italicFont:(SyntaxerFont *)italicFont mediumFont:(SyntaxerFont *)mediumFont themeKeys:(nullable NSDictionary<NSString *, SyntaxerColor *> *)colors;
@end

@interface Syntaxer : NSObject
// Reads LibprismaBundle.bundle/grammars.dat next to the class's bundle. Nil if it is missing.
// NSObject declares `init` non-null; here it really can fail, and Swift has to see that.
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wnullability"
-(nullable instancetype)init;
#pragma clang diagnostic pop
// The contents of grammars.dat.
-(instancetype)init:(NSData *)grammar;
// Nil when the code or the language has no UTF-8 form (a lone surrogate). Swift callers must not force-unwrap it.
-(nullable NSAttributedString *)syntax:(NSString *)code language:(NSString *)language theme:(SyntaxterTheme *)theme;
@end

NS_ASSUME_NONNULL_END
