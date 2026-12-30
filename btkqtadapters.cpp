#include "btkqtadapters.h"

namespace omniinput {

Scope toScope(BtkFocusToken::Scope scope)
{
   switch (scope) {
      case BtkFocusToken::Scope::Widget:      return Scope::Widget;
      case BtkFocusToken::Scope::Window:      return Scope::Window;
      case BtkFocusToken::Scope::Application: return Scope::Application;
      case BtkFocusToken::Scope::Workspace:   return Scope::Workspace;
      case BtkFocusToken::Scope::Global:      return Scope::Global;
   }
   return Scope::Widget;
}

ModalityPolicy toModalityPolicy(BtkFocusToken::ModalityPolicy policy)
{
   switch (policy) {
      case BtkFocusToken::ModalityPolicy::Shared:               return ModalityPolicy::Shared;
      case BtkFocusToken::ModalityPolicy::OwnerExclusive:       return ModalityPolicy::OwnerExclusive;
      case BtkFocusToken::ModalityPolicy::WindowExclusive:      return ModalityPolicy::WindowExclusive;
      case BtkFocusToken::ModalityPolicy::ApplicationExclusive: return ModalityPolicy::ApplicationExclusive;
      case BtkFocusToken::ModalityPolicy::SystemExclusive:      return ModalityPolicy::SystemExclusive;
   }
   return ModalityPolicy::Shared;
}

OwnerInfo toOwnerInfo(const BtkInputOwner &owner)
{
   OwnerInfo info;
   info.id = owner.ownerId().toStdString();
   info.capabilities = static_cast<std::uint32_t>(owner.capabilities().toInt());
   info.priority = owner.priority();
   info.local = owner.isLocal();
   return info;
}

TokenInfo toTokenInfo(const BtkFocusToken &token)
{
   TokenInfo info;
   info.id = token.tokenId().toStdString();
   info.ownerId = token.ownerId().toStdString();
   info.surfaceId = token.surfaceId().toStdString();
   info.scope = toScope(token.scope());
   info.modalityPolicy = toModalityPolicy(token.modalityPolicy());
   info.priority = token.priority();
   info.active = token.isActive();
   return info;
}

Claim toClaim(const BtkInputOwner &owner, const BtkFocusToken &token)
{
   return Claim{toOwnerInfo(owner), toTokenInfo(token)};
}

} // namespace omniinput
