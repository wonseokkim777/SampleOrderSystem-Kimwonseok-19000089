#pragma once
#include "ISampleModel.h"
#include <string>

class SampleModel : public ISampleModel {
public:
    bool add(const Sample& s) override;
    std::optional<Sample> findById(const std::string& id) const override;
    std::vector<Sample> findByName(const std::string& keyword) const override;
    std::vector<Sample> all() const override;
    bool updateStock(const std::string& id, int delta) override;
    int totalStock() const override;
    int count() const override;

    bool load(const std::string& path);
    bool save(const std::string& path) const;

private:
    std::vector<Sample> samples_;
};
