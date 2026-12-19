#ifndef PERMITVIEW_H
#define PERMITVIEW_H

#include <iostream>
#include <string>
#include <map>
#include "Permit.h"
using namespace std;

class PermitView
{
private:
    map<PermitStatus, string> statusNames;

public:

    PermitView()
    {
        statusNames[Requested] = "Requested";
        statusNames[Issued] = "Issued";
        statusNames[Active] = "Active";
        statusNames[Expired] = "Expired";
        statusNames[Revoked] = "Revoked";
        statusNames[Rejected] = "Rejected";
    }

    void displayPermit(Permit& permit)
    {
        cout << "Permit ID: " << permit.getPermitId() << endl;

        cout << "Issue Date: "
            << permit.getIssueDate().day << "/"
            << permit.getIssueDate().month << "/"
            << permit.getIssueDate().year << endl;

        cout << "Expiry Date: "
            << permit.getExpiryDate().day << "/"
            << permit.getExpiryDate().month << "/"
            << permit.getExpiryDate().year << endl;

        cout << "Status: " << statusNames[permit.getStatus()] << endl;
    }

    void displayMessage(string message)
    {
        cout << message << endl;
    }
};

#endif
