#include "date.h"
#include <memory>
#include <vector>

int main()
{
    using namespace kwonyonje2649061;

    try
    {
    date d{-2026,12,3}; d.print();
    dayOfYear c{d}; //슬라이싱 문제

    date* dPtr{&d}; dPtr -> print();
    dayOfYear* cPtr{dPtr}; cPtr -> print(); //슬라이싱 문제 해결

    dayOfYear* bPtr{ new date{2026, 11, 14} }; bPtr -> print();

    std::unique_ptr<dayOfYear> uPtr{std::make_unique<date>(2026, 12, 25)}; uPtr->print();

    std::vector<dayOfYear> vd;
    vd.push_back(c);
    vd.push_back(d);
    for (const auto& vi: vd) vi.print();

    std::vector<dayOfYear*> vp;
    vp.push_back(dPtr);
    vp.push_back(cPtr);
    vp.push_back(bPtr);
    for (const auto& vi: vp) vi -> print();

    std::vector<std::unique_ptr<dayOfYear>> vs;
    vs.push_back(std::move(uPtr));
    vs.push_back(std::make_unique<dayOfYear>(12,3));
    for (const auto& vi : vs) vi ->print();
    }
    catch(const myException& e)
    {
        std::cerr<< e.getMessage();
    }

    return 0;
}