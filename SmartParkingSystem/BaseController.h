#pragma once
#ifndef BASECONTROLLER_H
#define BASECONTROLLER_H

class BaseController {
public:

    virtual int getCount() const = 0;
    virtual ~BaseController() {}
};

#endif