// ======================================================================
// \title  LedTester.cpp
// \author lucal
// \brief  cpp file for Led component test harness implementation class
// ======================================================================

#include "LedTester.hpp"

namespace LedBlinker {

// ----------------------------------------------------------------------
// Construction and destruction
// ----------------------------------------------------------------------

LedTester ::LedTester() : LedGTestBase("LedTester", LedTester::MAX_HISTORY_SIZE), component("Led") {
    this->initComponents();
    this->connectPorts();
}

LedTester ::~LedTester() {
    this->component.deinit();
}

// ----------------------------------------------------------------------
// Tests
// ----------------------------------------------------------------------

void LedTester ::testBlinking() {


    //this test will make use of parameters so load them into the method
    
    this->component.loadParameters();

    // Cycle 0: Check that no previous states exist before any cycles have run
    this->invoke_to_run(0, 0);     // invoke the 'run' port to simulate running one cycle
    this->component.doDispatch();  // Trigger execution of async port
    ASSERT_EVENTS_LedState_SIZE(0);  // ensure no LedState change events we emitted
    ASSERT_from_gpioSet_SIZE(0);  // ensure gpio LED wasn't set
    ASSERT_TLM_LedTransitions_SIZE(0);  // ensure no LedTransitions were recorded

    // Setup for next cycles: Send command to enable blinking
    this->sendCmd_BLINKING_ON_OFF(0, 0, Fw::On::ON); // send command to turn blinking on
    this->component.doDispatch(); // Trigger execution of command handler
    ASSERT_CMD_RESPONSE_SIZE(1); // Assert that one command response was emitted
    ASSERT_CMD_RESPONSE(0, Led::OPCODE_BLINKING_ON_OFF, 0, Fw::CmdResponse::OK); // Assert that the command response reports success

    // Cycle 1: LED Initialization ->
    this->invoke_to_run(0, 0); //invoke the run port to simulate a running cycle
    this->component.doDispatch(); // Trigger execution of async port
    ASSERT_EVENTS_LedState_SIZE(1); // Assert that 1 events have been emitted (since CMD_RESPONSE was sent)
    ASSERT_EVENTS_LedState(0, Fw::On::ON);
    ASSERT_from_gpioSet_SIZE(1); // Assert that one gpio set call has been made
    ASSERT_from_gpioSet(0, Fw::Logic::HIGH); // Assert that the LED is HIGH (ON)
    ASSERT_TLM_LedTransitions(0,1); // Assert that there has been 1 transition


    // Cycle 2: Led On->Off
    this->invoke_to_run(0, 0); //invoke the run port to simulate a running cycle
    this->component.doDispatch(); // Trigger execution of async port
    ASSERT_EVENTS_LedState_SIZE(2); // Assert that 2 events hav been emitted (cycle 1 and cycle 2 up to this point)
    ASSERT_EVENTS_LedState(1, Fw::On::OFF); // Assert that the second event reports the LED is OFF
    ASSERT_from_gpioSet_SIZE(2);
    ASSERT_from_gpioSet(1, Fw::Logic::LOW); // Assert that the LED is LOW (OFF)
    ASSERT_TLM_LedTransitions(1,2); // Assert that there has been 2 transitions

    // Cycle 3: LED off->On
    this->invoke_to_run(0, 0); //invoke the run port to simulate a running cycle
    this->component.doDispatch(); // Trigger execution of async port
    ASSERT_EVENTS_LedState_SIZE(3); // Assert that 3 events hav been emitted (cycle 1, cycle 2, and cycle 3 up to this point)
    ASSERT_EVENTS_LedState(2, Fw::On::ON); // Assert that the third event reports the LED is ON
    ASSERT_from_gpioSet_SIZE(3);
    ASSERT_from_gpioSet(2, Fw::Logic::HIGH); // Assert that the LED is HIGH (ON)
    ASSERT_TLM_LedTransitions(2,3); // Assert
}
void LedTester ::testBlinkingInterval() {
    //Test that parameter update works
    //Enable LED Blinking
    this->sendCmd_BLINKING_ON_OFF(0, 0, Fw::On::ON);
    this->component.doDispatch(); // Trigger execution of command handler

    //Set blink interval to 10 cycles
    U32 blinkInterval = 10;
    this->paramSet_BlinkInterval(blinkInterval, Fw::ParamValid::VALID);
    this->paramSend_BlinkInterval(0,0); // Send the parameter update
    ASSERT_EVENTS_BlinkIntervalSet_SIZE(1); // Assert that the parameter update event was emitted

    for (U32 i = 0; i < blinkInterval; i++){
        this->invoke_to_run(0, 0); //invoke the run port to simulate a running cycle
        this->component.doDispatch(); // Trigger execution of async port
        }
    
    // Assert that the LED toggled after 10 cycles
    ASSERT_EVENTS_LedState_SIZE(blinkInterval);
    ASSERT_from_gpioSet_SIZE(blinkInterval);
    ASSERT_TLM_LedTransitions(this->tlmHistory_LedTransitions->size() - 1, blinkInterval); // Assert that there was a transition at the blink interval
    
    }

    // // Handlers for typed from Ports
    // Drv::GpioStatus LedBlinker::from_gpioSet_handler(const FwIndexType portNum, const Fw::Logic& state) {
    //     this->pushFromPortEntry_gpioSet(state);
    //     return Drv::GpioStatus::OP_OK;
    // }


}  // namespace LedBlinker
