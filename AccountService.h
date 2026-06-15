#ifndef ACCOUNTSERVICE_H
#define ACCOUNTSERVICE_H

#include "UserRepo.h"
#include "LoanRepo.h"
#include "Catalogue.h"
#include "RepoManager.h"

class AccountService {

    public:
        AccountService();
        void displayActiveLoans(int);
        void displayActiveHolds(int);
        vector<Loan*> getActiveLoans(int patronId);


    private:
        PatronRepo* patrons;
        LoanRepo* loans;
        Catalogue* catalogue;

};


#endif
