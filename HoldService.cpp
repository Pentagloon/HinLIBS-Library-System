#include "HoldService.h"

HoldService::HoldService() {
    catalogue = &RepoManager::getInstance().getCatalogue();
    holds = &RepoManager::getInstance().getHoldRepo();
    patrons = &RepoManager::getInstance().getPatronsRepo();
    loans = &RepoManager::getInstance().getLoanRepo();
}

HoldResult HoldService::placeHold(int patronId, int itemId)
{
    Patron* p1 = patrons->getPatronById(patronId);
    Item*   i1 = catalogue->getItemById(itemId);
    if (!p1 || !i1) return HoldResult::CancelHoldFailed; // generic failure

    auto itemHolds = holds->getHoldsByItem(itemId);
    // item is available
    if (!i1->isCheckedOut() && itemHolds.empty())
        return HoldResult::CurrentlyAvailable;

    // patron already has this item checked out
    if (Loan* active = loans->getLoanByItem(itemId)) {
        if (active->getPatronId() == patronId) return HoldResult::AlreadyCheckedOut;
    }
    // patron already has a hold on this item
    for (Hold* h : itemHolds) {
        if (h && h->getPatronId() == patronId)
            return HoldResult::AlreadyHasHold;
    }

    holds->addHold(patronId, itemId);

    // persist onHold flag
    catalogue->setOnHold(itemId, true);

    return HoldResult::Success;
}

HoldResult HoldService::cancelHold(int patronId, int itemId)
{
    Patron* p1 = patrons->getPatronById(patronId);
    Item*   i1 = catalogue->getItemById(itemId);
    if (!p1 || !i1) return HoldResult::CancelHoldFailed;

    auto queue = holds->getHoldsByItem(itemId);
    Hold* targetHold = nullptr;
    for (Hold* h : queue) {
        if (h && h->getPatronId() == patronId) { targetHold = h; break; }
    }
    if (!targetHold) return HoldResult::NoHoldOnItem;

    if (!holds->removeHold(targetHold->getHoldId()))
        return HoldResult::CancelHoldFailed;

    // persist onHold flag (true iff holds remain)
    const bool stillHasHolds = !holds->getHoldsByItem(itemId).empty();
    catalogue->setOnHold(itemId, stillHasHolds);

    return HoldResult::Success;
}


Hold* HoldService::getHoldForPatronItem(int patronId, int itemId)
{

    auto queue = holds->getHoldsByItem(itemId);

    for (Hold* h : queue) {
        if (!h) {
            continue;
        }
        if (h->getPatronId() == patronId && h->getItemId() == itemId) {
            return h;
        }
    }

    return nullptr;
}
