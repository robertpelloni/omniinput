/***********************************************************************
*
* OmniInput — Qt adapters for the arbitrator (M1, v0).
*
* Thin conversions from the Qt-typed M0 vocabulary (BtkInputOwner /
* BtkFocusToken) to the arbitrator's neutral value types. This is the
* only arbitrator-side code that depends on Qt (CONSENSUS Q1: neutral
* core + thin adapters). The M0 sources themselves are not modified.
*
***********************************************************************/

#ifndef OMNIINPUT_QT_ADAPTERS_H
#define OMNIINPUT_QT_ADAPTERS_H

#include "btkinputarbitrator.h"
#include "btkfocustoken.h"
#include "btkinputowner.h"

namespace omniinput {

OwnerInfo toOwnerInfo(const BtkInputOwner &owner);
TokenInfo toTokenInfo(const BtkFocusToken &token);
Claim toClaim(const BtkInputOwner &owner, const BtkFocusToken &token);

Scope toScope(BtkFocusToken::Scope scope);
ModalityPolicy toModalityPolicy(BtkFocusToken::ModalityPolicy policy);

} // namespace omniinput

#endif
