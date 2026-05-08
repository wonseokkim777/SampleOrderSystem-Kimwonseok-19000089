#pragma once
#include "Sample.h"
#include <vector>
#include <optional>
#include <string>

class ISampleModel {
public:
    virtual ~ISampleModel() = default;
    virtual bool add(const Sample& s) = 0;
    virtual std::optional<Sample> findById(const std::string& id) const = 0;
    virtual std::vector<Sample> findByName(const std::string& keyword) const = 0;
    virtual std::vector<Sample> all() const = 0;
    virtual bool updateStock(const std::string& id, int delta) = 0;
    virtual int totalStock() const = 0;
    virtual int count() const = 0;
};
