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

// No nullability annotations, as in both original headers: Swift imports these initializers and
// `syntax:` as implicitly unwrapped, and callers use `guard let` / `!` on them. iOS -init returns nil
// when grammars.dat is missing.

@interface SyntaxterTheme : NSObject
@property (nonatomic, assign) BOOL dark;
@property (nonatomic, strong) SyntaxerColor *textColor;
@property (nonatomic, strong) SyntaxerFont *textFont;
@property (nonatomic, strong) SyntaxerFont *italicFont;
@property (nonatomic, strong) SyntaxerFont *mediumFont;
// Token colours by Prism type or alias. Nil uses the built-in light or dark palette, by `dark`.
@property (nonatomic, strong) NSDictionary<NSString *, SyntaxerColor *> *colors;
// The built-in palettes (iOS).
-(id)initWithDark:(BOOL)dark textColor:(SyntaxerColor *)textColor textFont:(SyntaxerFont *)textFont italicFont:(SyntaxerFont *)italicFont mediumFont:(SyntaxerFont *)mediumFont;
// The caller's palette (macOS).
-(id)initWithDark:(BOOL)dark textColor:(SyntaxerColor *)textColor textFont:(SyntaxerFont *)textFont italicFont:(SyntaxerFont *)italicFont mediumFont:(SyntaxerFont *)mediumFont themeKeys:(NSDictionary<NSString *, SyntaxerColor *> *)colors;
@end

@interface Syntaxer : NSObject
// Reads LibprismaBundle.bundle/grammars.dat next to the class's bundle. Nil if it is missing.
-(id)init;
// The contents of grammars.dat.
-(id)init:(NSData *)grammar;
// Nil when the code or the language has no UTF-8 form (a lone surrogate). Swift callers must not force-unwrap it.
-(NSAttributedString *)syntax:(NSString *)code language:(NSString *)language theme:(SyntaxterTheme *)theme;
@end
