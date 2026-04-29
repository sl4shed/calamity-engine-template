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

    // Runs when an input event is triggered
    void input(InputEvent& event) {
        // here you can dynamic_cast the event to figure out exactly what type of event it is:
        
        /*
        InputEventKey* keyEvent = dynamic_cast<InputEventKey *>(&event);
        if(keyEvent && ... other conditions here ...) {
            // code here
        }        
        */

        // or you can do this if you have actions set up properly in InputRegistry:

        /*
        if(event.isActionPressed("myAction")) {
            // code here
        }
        */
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