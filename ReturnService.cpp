// ReturnService.cpp
#include "ReturnService.h"
#include "timeUtils.h"

returnService::returnService(){
    catalogue = &RepoManager::getInstance().getCatalogue();
    patrons = &RepoManager::getInstance().getPatronsRepo();
    loans = &RepoManager::getInstance().getLoanRepo();
}

ReturnResult returnService::returnItem(int patronId, int itemId)
{
    Loan* L1 = loans->getLoanByItem(itemId);
    if (!L1) return ReturnResult::NoActiveLoan;
    if (L1->getPatronId() != patronId) return ReturnResult::CheckedOutByAnotherPatron;

    Item* i1 = catalogue->getItemById(itemId);
    Patron* p1 = patrons->getPatronById(patronId);
    if (!i1 || !p1) return ReturnResult::InvalidPatronOrItem;

    const std::time_t ret = now_epoch();
    if (!loans->markReturned(itemId, ret))
        return ReturnResult::MarkReturnedFailed;

    // Persist item availability
    catalogue->setCheckedOut(itemId, false);

    // catalogue->setOnHold(itemId, !RepoManager::getInstance().getHoldRepo().getHoldsByItem(itemId).empty());

    p1->removeActiveLoan(itemId); // optional/safe
    return ReturnResult::Success;
}

