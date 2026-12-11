// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -fcxx-exceptions -fexceptions -DVALID -emit-llvm -o - %s | FileCheck %s --check-prefix=VALID
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -fcxx-exceptions -fexceptions -DVOID_VOID -emit-llvm -o - %s | FileCheck %s --check-prefix=VOID_VOID --implicit-check-not=nounwind
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -fcxx-exceptions -fexceptions -DVOID_INT -emit-llvm -o - %s | FileCheck %s --check-prefix=VOID_INT --implicit-check-not=nounwind
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -fcxx-exceptions -fexceptions -DNARROW -emit-llvm -o - %s | FileCheck %s --check-prefix=NARROW --implicit-check-not=nounwind

// Verify that only matching extern "C" umask declarations receive BuiltinAttr
// (and thus the implicit NoThrow / nounwind attribute).

#ifdef VALID
extern "C" unsigned umask(unsigned);
void test() { (void)umask(022); }
// VALID: declare i32 @umask(i32 noundef) #[[ATTR:[0-9]+]]
// VALID: attributes #[[ATTR]] = { nounwind
#elif defined(VOID_VOID)
extern "C" void umask(void);
void test() { umask(); }
// VOID_VOID: declare void @umask() #[[ATTR:[0-9]+]]
// VOID_VOID: attributes #[[ATTR]] = {
#elif defined(VOID_INT)
extern "C" void umask(int);
void test() { umask(0); }
// VOID_INT: declare void @umask(i32 noundef) #[[ATTR:[0-9]+]]
// VOID_INT: attributes #[[ATTR]] = {
#elif defined(NARROW)
extern "C" unsigned char umask(unsigned char);
void test() { (void)umask(0); }
// NARROW: declare i8 @umask(i8 noundef) #[[ATTR:[0-9]+]]
// NARROW: attributes #[[ATTR]] = {
#endif
