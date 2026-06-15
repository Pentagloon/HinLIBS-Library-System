#ifndef CHECKOUTSERVICE_H
#define CHECKOUTSERVICE_H

#include "LoanRepo.h"
#include "UserRepo.h"
#include "Catalogue.h"
#include "HoldRepo.h"
#include "RepoManager.h"

enum class CheckoutResult {
    Success,
    AlreadyCheckedOut,
    TooManyLoans,
    PatronDoesNotExist,
    ItemDoesNotExist,
    ItemOnHold
};

class checkOutService {

    public:
        checkOutService();
        CheckoutResult checkOutItem(int, int);



    private:
        Catalogue* catalogue;
        PatronRepo* patrons;
        LoanRepo* loans;
        HoldRepo* holds;
};
#endif
