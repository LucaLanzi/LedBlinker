// ======================================================================
// \title  Led.hpp
// \author lucal
// \brief  hpp file for Led component implementation class
// ======================================================================

#ifndef LedBlinker_Led_HPP
#define LedBlinker_Led_HPP

#include "LedNamespace/Components/Led/LedComponentAc.hpp"

namespace LedBlinker {

class Led final : public LedComponentBase {
  public:
    // ----------------------------------------------------------------------
    // Component construction and destruction
    // ----------------------------------------------------------------------

    //! Construct Led object
    Led(const char* const compName  //!< The component name
    );

    //! Destroy Led object
    ~Led();

  private:
    // ----------------------------------------------------------------------
    // Handler implementations for commands
    // ----------------------------------------------------------------------
    Fw::On m_state = Fw::On::OFF;
    //private object member called m_state of type Fw::On that is initialized to Fw::On::OFF (enum type)
    
    U64 m_transitions= 0;
    //private object member called m_transitions of type U64 to hold transition count
    
    U64 m_toggleCounter = 0;
    //private object member called m_toggleCounter of type U64 to hold toggle count
    bool m_blinking = false;
    //private object member called m_blinking of type bool to hold blinking state

    //Emit parameter has been updated
    void parameterUpdated(FwPrmIdType id) override;

    void run_handler(FwIndexType portNum,  //!< The port number
                     U32 context  //!< The call order
                     ) override;
    //! Handler implementation for command BLINKING_ON_OFF
    //!
    //! generate a command called BLINKING_ON_OFF that is invoked by a rategroup. BLINKING_ON_OFF generates an Fw.On
    //! type
    void BLINKING_ON_OFF_cmdHandler(FwOpcodeType opCode,  //!< The opcode
                                    U32 cmdSeq,           //!< The command sequence number
                                    Fw::On onOff          //!< generate Fw.On type called onOff
                                    ) override;
};

}  // namespace LedBlinker

#endif
