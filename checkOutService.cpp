#include "checkOutService.h"
#include <iostream>

checkOutService::checkOutService() {
    catalogue = &RepoManager::getInstance().getCatalogue();
    holds = &RepoManager::getInstance().getHoldRepo();
    patrons = &RepoManager::getInstance().getPatronsRepo();
    loans = &RepoManager::getInstance().getLoanRepo();
}

CheckoutResult checkOutService::checkOutItem(int patronId, int itemId)
{
    Patron* p1 = patrons->getPatronById(patronId);
    Item*   i1 = catalogue->getItemById(itemId);

    if (!p1) return CheckoutResult::PatronDoesNotExist;
    if (!i1) return CheckoutResult::ItemDoesNotExist;

    if (i1->isCheckedOut()) return CheckoutResult::AlreadyCheckedOut;

    // Use LoanRepo as truth (works after restart)
    if (loans->getLoanByPatron(patronId).size() >= 3)
        return CheckoutResult::TooManyLoans;

    auto itemQueue = holds->getHoldsByItem(i1->getItemId());
    // no holds, proceed to checkout
    if (itemQueue.empty()) {
        Loan& newLoan = loans->addLoan(p1->getPatronId(), i1->getItemId(), 14);

        // Persist item state
        catalogue->setCheckedOut(i1->getItemId(), true);
        catalogue->setOnHold(i1->getItemId(), false); // optional

        // optional session convenience
        p1->addActiveLoan(&newLoan);

        return CheckoutResult::Success;
    }
    // holds exist, only allow checkout if first in queue
    Hold* nextHold = itemQueue[0];
    if (nextHold->getPatronId() != p1->getPatronId())
        return CheckoutResult::ItemOnHold;

    // remove hold, then checkout
    holds->removeHold(nextHold->getHoldId());

    Loan& newLoan = loans->addLoan(p1->getPatronId(), i1->getItemId(), 14);

    catalogue->setCheckedOut(i1->getItemId(), true);

    // keep onHold consistent with remaining queue
    const bool stillHasHolds = !holds->getHoldsByItem(i1->getItemId()).empty();
    catalogue->setOnHold(i1->getItemId(), stillHasHolds);

    p1->addActiveLoan(&newLoan);
    return CheckoutResult::Success;
}

