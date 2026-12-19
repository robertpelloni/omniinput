#include <btkfocustoken.h>
#include <btkinputowner.h>

#include <cstdio>

static int failures = 0;

static void expect(bool ok, const char *what)
{
   if (!ok) {
      std::fprintf(stderr, "FAIL: %s\n", what);
      ++failures;
   }
}

int main()
{
   BtkInputOwner defaultOwner;
   expect(!defaultOwner.isValid(), "default owner is invalid");
   expect(defaultOwner.hasCapability(BtkInputOwner::PointerCapability),
          "default owner has pointer capability");
   expect(defaultOwner.hasCapability(BtkInputOwner::KeyboardCapability),
          "default owner has keyboard capability");

   BtkInputOwner owner("owner-1", "session-1", "Alice");
   expect(owner.isValid(), "explicit owner is valid");
   expect(owner.ownerId() == QString("owner-1"), "owner id round-trips");
   owner.setPriority(5);
   expect(owner.priority() == 5, "priority round-trips");
   owner.addDeviceId("dev-1");
   expect(owner.ownsDevice("dev-1"), "device ownership");
   expect(!owner.ownsDevice("dev-2"), "unknown device not owned");

   BtkFocusToken defaultToken;
   expect(!defaultToken.isValid(), "default token is invalid");
   expect(defaultToken.isActive(), "default token is active");
   expect(defaultToken.scope() == BtkFocusToken::Scope::Widget, "default scope is Widget");
   expect(defaultToken.modalityPolicy() == BtkFocusToken::ModalityPolicy::Shared,
          "default modality policy is Shared");

   BtkFocusToken token("tok-1", "owner-1", "win-1");
   expect(token.isValid(), "explicit token is valid");
   expect(token.matches(QString("owner-1"), QString("win-1")), "token matches owner+surface");
   expect(!token.matches(QString("owner-2"), QString("win-1")), "token rejects other owner");
   token.setActive(false);
   expect(!token.isActive(), "active flag round-trips");
   token.setScope(BtkFocusToken::Scope::Window);
   expect(token.scope() == BtkFocusToken::Scope::Window, "scope round-trips");

   if (failures == 0) {
      std::printf("smoke: all checks passed\n");
      return 0;
   }
   std::fprintf(stderr, "smoke: %d check(s) failed\n", failures);
   return 1;
}
