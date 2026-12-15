#pragma once

#include <unl/resources.hpp>

class Resource {
public:
    Resource(unl::resource_id i, unl::resource_t t) : id(i), type(t) {}
    
    unl::resource_id id;
    unl::resource_t type;
};