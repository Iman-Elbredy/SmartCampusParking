#ifndef PERMIT_H
#define PERMIT_H

#include "Date.h"
using namespace std;

enum PermitStatus
{
    Requested,
    Issued,
    Active,
    Expired,
    Revoked,
    Rejected
};

class Permit
{
private:
    int permitId;
    Date issueDate;
    Date expiryDate;
    PermitStatus status;

public:

    Permit(int permitId, Date issueDate, Date expiryDate, PermitStatus status)
    {
        this->permitId = permitId;
        this->issueDate = issueDate;
        this->expiryDate = expiryDate;
        this->status = status;
    }

    virtual ~Permit()
    {
    }

    void issue()
    {
        if (status == Requested)
            status = Issued;
    }

    void reject()
    {
        if (status == Requested)
            status = Rejected;
    }

    void renew()
    {
        if (status == Expired)
            status = Issued;
    }

    void revoke()
    {
        if (status == Issued || status == Active)
            status = Revoked;
    }

    // checks only, does not change the permit
    // subclasses (like GuestPass) can override it with stricter rules
    virtual bool isValid(Date today)
    {
        if (status == Revoked || status == Expired ||
            status == Requested || status == Rejected)
            return false;

        if (today.isBefore(issueDate))
            return false;

        if (expiryDate.isBefore(today))
            return false;

        return true;
    }

    bool isValid()
    {
        return isValid(Date::today());
    }

    // updates the status (Issued -> Active, Active -> Expired)
    void updateStatus(Date today)
    {
        if (status != Issued && status != Active)
            return;

        if (expiryDate.isBefore(today))
            status = Expired;
        else if (!today.isBefore(issueDate))
            status = Active;
    }

    void updateStatus()
    {
        updateStatus(Date::today());
    }

    int getPermitId()
    {
        return permitId;
    }

    void setPermitId(int permitId)
    {
        this->permitId = permitId;
    }

    Date getIssueDate()
    {
        return issueDate;
    }

    void setIssueDate(Date issueDate)
    {
        this->issueDate = issueDate;
    }

    Date getExpiryDate()
    {
        return expiryDate;
    }

    void setExpiryDate(Date expiryDate)
    {
        this->expiryDate = expiryDate;
    }

    PermitStatus getStatus()
    {
        return status;
    }

    void setStatus(PermitStatus status)
    {
        this->status = status;
    }
};

#endif
