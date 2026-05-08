#pragma once
#include "../Model/SampleModel.h"
#include "../View/SampleView.h"

class SampleController {
public:
    SampleController(SampleModel& model, SampleView& view);
    void run();

private:
    SampleModel& model_;
    SampleView&  view_;

    void doAdd();
    void doList();
    void doSearch();
};
