#pragma once
#include <cereal/types/polymorphic.hpp>
#include <cereal/archives/json.hpp>
#include <fmt/format.h>

#include "backend/core/node/components.hpp"
#include "backend/core/ui/label.hpp"

class ExampleScript : public Script
{
// All your variables would theoretically go here, in the private area.
//
// int someVariable; 

public:
    // You could also have public variables!

    /////////////////////////////////////////////////////////////////////////////////////////////////

    // Here you can have specific logic for when your script is serialized/deserialized using cereal.
    // For more info, take a look at the cereal library documentation.
    template <class Archive>
    void save(Archive &ar) const {
        // ar(someVariable)
    }

    template <class Archive>
    void load(Archive &ar) {
        // ar(someVariable)
    }

    /////////////////////////////////////////////////////////////////////////////////////////////////

    // Runs when the parent node is initialized.
    void initialize()
    {
        // someVariable = 2;
    }

    // Runs once per frame.
    void update(float deltaTime)
    {
        // someVariable = someVariable + static_cast<int>(deltaTime * 100);
    }

    // Physics update runs at 60fps.
    void physicsUpdate()
    {
        
    }

    // Runs when the engine is shutdown in the main.cpp file.
    void shutdown() 
    {

    }
};

CEREAL_REGISTER_TYPE(ExampleScript);
CEREAL_REGISTER_POLYMORPHIC_RELATION(Script, ExampleScript);