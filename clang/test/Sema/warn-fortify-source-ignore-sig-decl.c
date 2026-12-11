// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -x c %s -DMISMATCHED_ATTRS -verify
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -x c++ %s -DMISMATCHED_ATTRS -verify
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -x c++ %s -DMISMATCHED_CXX_REF -verify
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -x c -std=c17 %s -DMISMATCHED_KR -verify
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -x c -std=c17 %s -DKR_THEN_PROTO -verify
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -x c %s -DOVERLOADABLE -verify
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -x c++ %s -DOVERLOADABLE -verify
// RUN: %clang_cc1 -triple x86_64-unknown-linux-gnu -x c -std=c17 %s -DSHADOWED_NONPROTO -verify

typedef unsigned long size_t;
typedef long ssize_t;
typedef unsigned int socklen_t;
typedef unsigned long nfds_t;
typedef unsigned long sigset_t;
typedef unsigned long sigset64_t;
struct sockaddr;
struct other_addr;
struct timespec;

#ifdef MISMATCHED_ATTRS
// Mismatched extern "C" declarations (narrow mode_t, non-integer return, wrong
// addrlen pointee, wrong arity, wrong struct tag, variadic, non-record pointer,
// or non-pointer sigmask) must not receive BuiltinAttr, so diagnose_as_builtin
// rejects referencing them.
struct pollfd {
  int fd;
  short events;
  short revents;
};

#ifdef __cplusplus
extern "C" {
#endif
unsigned char umask(unsigned char);
void recv(int fd, void *buf, size_t len, int flags);
ssize_t recvfrom(int fd, void *buf, size_t len, int flags,
                 struct sockaddr *addr, void *addrlen);
int send(int fd, const void *buf, size_t len);
int sendto(int fd, const void *buf, size_t len, int flags,
           const struct other_addr *addr, socklen_t addrlen);
int poll(struct pollfd *fds, nfds_t nfds, int timeout, ...);
int ppoll(void *fds, nfds_t nfds, const struct timespec *tmo_p,
          const sigset_t *sigmask);
int ppoll64(struct pollfd *fds, nfds_t nfds, const struct timespec *tmo_p,
            int sigmask);
#ifdef __cplusplus
}
#endif

unsigned char w_umask(unsigned char m) __attribute__((diagnose_as_builtin(umask, 1))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
void w_recv(int fd, void *buf, size_t len, int flags) __attribute__((diagnose_as_builtin(recv, 1, 2, 3, 4))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
ssize_t w_recvfrom(int fd, void *buf, size_t len, int flags,
                   struct sockaddr *addr, void *addrlen) __attribute__((diagnose_as_builtin(recvfrom, 1, 2, 3, 4, 5, 6))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
int w_send(int fd, const void *buf, size_t len) __attribute__((diagnose_as_builtin(send, 1, 2, 3))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
int w_sendto(int fd, const void *buf, size_t len, int flags,
             const struct other_addr *addr, socklen_t addrlen) __attribute__((diagnose_as_builtin(sendto, 1, 2, 3, 4, 5, 6))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
int w_poll(struct pollfd *fds, nfds_t nfds, int timeout, ...) __attribute__((diagnose_as_builtin(poll, 1, 2, 3))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
int w_ppoll(void *fds, nfds_t nfds, const struct timespec *tmo_p,
            const sigset_t *sigmask) __attribute__((diagnose_as_builtin(ppoll, 1, 2, 3, 4))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
int w_ppoll64(struct pollfd *fds, nfds_t nfds, const struct timespec *tmo_p,
              int sigmask) __attribute__((diagnose_as_builtin(ppoll64, 1, 2, 3, 4))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}

#elif defined(MISMATCHED_CXX_REF)
// C++ reference parameters must not satisfy pointer parameter checks.
struct pollfd {
  int fd;
  short events;
  short revents;
};

extern "C" {
ssize_t recvfrom(int fd, void *buf, size_t len, int flags,
                 struct sockaddr *addr, socklen_t &addrlen);
ssize_t sendto(int fd, const void *buf, size_t len, int flags,
               const struct sockaddr &addr, socklen_t addrlen);
int poll(struct pollfd &fds, nfds_t nfds, int timeout);
int ppoll(struct pollfd *fds, nfds_t nfds, const struct timespec &tmo_p,
          const sigset_t *sigmask);
}

ssize_t w_recvfrom(int fd, void *buf, size_t len, int flags,
                   struct sockaddr *addr, socklen_t &addrlen) __attribute__((diagnose_as_builtin(recvfrom, 1, 2, 3, 4, 5, 6))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
ssize_t w_sendto(int fd, const void *buf, size_t len, int flags,
                 const struct sockaddr &addr, socklen_t addrlen) __attribute__((diagnose_as_builtin(sendto, 1, 2, 3, 4, 5, 6))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
int w_poll(struct pollfd &fds, nfds_t nfds, int timeout) __attribute__((diagnose_as_builtin(poll, 1, 2, 3))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
int w_ppoll(struct pollfd *fds, nfds_t nfds, const struct timespec &tmo_p,
            const sigset_t *sigmask) __attribute__((diagnose_as_builtin(ppoll, 1, 2, 3, 4))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}

#elif defined(MISMATCHED_KR)
// Non-prototype K&R declarations and union pollfd must not receive BuiltinAttr.
union pollfd {
  int fd;
};

extern int umask();
extern ssize_t recv();
extern int poll();
extern int ppoll(union pollfd *fds, nfds_t nfds, const struct timespec *tmo_p,
                 const sigset_t *sigmask);

int w_umask(void) __attribute__((diagnose_as_builtin(umask))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
ssize_t w_recv(void) __attribute__((diagnose_as_builtin(recv))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
int w_poll(void) __attribute__((diagnose_as_builtin(poll))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}
int w_ppoll(union pollfd *fds, nfds_t nfds, const struct timespec *tmo_p,
            const sigset_t *sigmask) __attribute__((diagnose_as_builtin(ppoll, 1, 2, 3, 4))); // expected-error {{'diagnose_as_builtin' attribute requires parameter 1 to be a builtin function}}

#elif defined(KR_THEN_PROTO)
// A prototyped redeclaration following a K&R non-prototype declaration still
// receives BuiltinAttr and diagnoses calls.
struct pollfd {
  int fd;
  short events;
  short revents;
};

extern unsigned umask(); // expected-warning {{a function declaration without a prototype is deprecated in all versions of C}}
extern unsigned umask(unsigned); // expected-note {{conflicting prototype is here}}
extern int poll(); // expected-warning {{a function declaration without a prototype is deprecated in all versions of C}}
extern int poll(struct pollfd *, nfds_t, int); // expected-note {{conflicting prototype is here}}

void call_kr_then_proto(void) {
  struct pollfd fds[2];
  (void)umask(01000); // expected-warning {{'umask' argument sets non-file-permission bits (01000); those bits are ignored}}
  (void)poll(fds, 3, 0); // expected-warning {{'poll' size argument is too large; destination buffer has size 16, but size argument is 24}}
}

#elif defined(OVERLOADABLE)
// glibc/Bionic-style overloadable fortify wrappers with pass_object_size
// still receive BuiltinAttr and diagnose calls.
struct pollfd {
  int fd;
  short events;
  short revents;
};

#ifdef __cplusplus
extern "C" {
#endif
extern ssize_t recv(int fd, void *buf, size_t len, int flags);
extern int poll(struct pollfd *fds, nfds_t nfds, int timeout);

extern __inline __attribute__((always_inline, gnu_inline, overloadable))
ssize_t recv(int fd, void *const buf __attribute__((pass_object_size(0))),
             size_t len, int flags) {
  return 0;
}

extern __inline __attribute__((always_inline, gnu_inline, overloadable))
int poll(struct pollfd *const fds __attribute__((pass_object_size(0))),
         nfds_t nfds, int timeout) {
  return 0;
}
#ifdef __cplusplus
}
#endif

void call_overloadable_wrappers(int fd) {
  char buf[10];
  struct pollfd fds[2];
  (void)recv(fd, buf, 10, 0);
  (void)recv(fd, buf, 11, 0); // expected-warning {{'recv' size argument is too large; destination buffer has size 10, but size argument is 11}}
  (void)poll(fds, 2, 0);
  (void)poll(fds, 3, 0); // expected-warning {{'poll' size argument is too large; destination buffer has size 16, but size argument is 24}}
}

#elif defined(SHADOWED_NONPROTO)
// Shadowed block-scope non-prototype redeclarations inherit BuiltinAttr
// without inheriting the prototype (even when the file-scope decl has a body);
// verify calls do not crash.
struct pollfd {
  int fd;
  short events;
  short revents;
};

int umask(int m) { return m; }
extern int poll(struct pollfd *, nfds_t, int);

void call_shadowed_nonproto(void) {
  int umask = 0;
  int poll = 0;
  (void)umask;
  (void)poll;
  {
    extern int umask(); // expected-warning {{a function declaration without a prototype is deprecated in all versions of C}}
    extern int poll(); // expected-warning {{a function declaration without a prototype is deprecated in all versions of C}}
    (void)umask(); // expected-warning {{too few arguments in call to 'umask'}}
    (void)umask((_BitInt(8))0); // expected-warning {{passing arguments to 'umask' without a prototype is deprecated}}
    (void)poll();
    (void)poll(1, 2, 3); // expected-warning {{passing arguments to 'poll' without a prototype is deprecated}}
  }
}
#endif
