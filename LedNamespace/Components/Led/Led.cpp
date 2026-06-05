// ======================================================================
// \title  Led.cpp
// \author lucal
// \brief  cpp file for Led component implementation class
// ======================================================================

#include "LedNamespace/Components/Led/Led.hpp"

namespace LedBlinker {

// ----------------------------------------------------------------------
// Component construction and destruction
// ----------------------------------------------------------------------

Led ::Led(const char* const compName) : LedComponentBase(compName) {}

Led ::~Led() {}

// ----------------------------------------------------------------------
// Handler implementations for commands
// ----------------------------------------------------------------------
void Led ::run_handler(FwIndexType portNum, U32 context) {
    // Read back the parameter value
    Fw::ParamValid isValid = Fw::ParamValid::INVALID;
    U32 interval = this->paramGet_BlinkInterval(isValid);
    FW_ASSERT((isValid != Fw::ParamValid::INVALID) && (isValid != Fw::ParamValid::UNINIT),
              static_cast<FwAssertArgType>(isValid));

    // Only perform actions when set to blinking
    if (this->m_blinking && (interval != 0)) {
        // If toggling state
        if (this->m_toggleCounter == 0) {
            // Toggle state
            this->m_state = (this->m_state == Fw::On::ON) ? Fw::On::OFF : Fw::On::ON;
            this->m_transitions++;

            //Report the number of LED transitions (this->m_transitions) on channel LedTransitions
            this->tlmWrite_LedTransitions(this->m_transitions);
        

            // Port may not be connected, so check before sending output
            if (this->isConnected_gpioSet_OutputPort(0)) {
                this->gpioSet_out(0, (Fw::On::ON == this->m_state) ? Fw::Logic::HIGH : Fw::Logic::LOW);
            }

            // Emit an event LedState to report the LED state (this->m_state).
            this->log_ACTIVITY_LO_LedState(this->m_state);
        }

        this->m_toggleCounter = (this->m_toggleCounter + 1) % interval;
    }
    // We are not blinking
    else {
        if (this->m_state == Fw::On::ON) {
            // Port may not be connected, so check before sending output
            if (this->isConnected_gpioSet_OutputPort(0)) {
                this->gpioSet_out(0, Fw::Logic::LOW);
            }

            this->m_state = Fw::On::OFF;
            //set m_state to be of Fw::On::OFF
            
            this->log_ACTIVITY_LO_LedState(this->m_state);
            // Emit an event LedState to report the LED state (this->m_state).
        }
    }
}

void Led ::BLINKING_ON_OFF_cmdHandler(FwOpcodeType opCode, U32 cmdSeq, Fw::On onOff) {
    this->m_toggleCounter = 0;
     // Reset count on any successful command
   this->m_blinking = Fw::On::ON == onOff;
    // set m_blinking state to Fw::On::ON if onOff is Fw::On::ON, otherwise not blinking

    this->log_ACTIVITY_HI_SetBlinkingState(onOff);
    // Log the blinking state 

    this->cmdResponse_out(opCode, cmdSeq, Fw::CmdResponse::OK);
    // send command response of OK to GDS
    }

 void Led ::parameterUpdated(FwPrmIdType id) {
    Fw::ParamValid isValid = Fw::ParamValid::INVALID;
    // Instantiate isValid of class, set to INVALID enum value
        switch(id){
            case PARAMID_BLINKINTERVAL: {
                U32 interval = this->paramGet_BlinkInterval(isValid);
                FW_ASSERT(isValid == Fw::ParamValid::VALID, static_cast<FwAssertArgType>(isValid));
                this->log_ACTIVITY_HI_BlinkIntervalSet(interval);
                break;
            }

            default:
                // Unknown parameter ID; assert
                FW_ASSERT(false, static_cast<FwAssertArgType>(id));
                break;
        }
 } 


}  // namespace LedBlinker
