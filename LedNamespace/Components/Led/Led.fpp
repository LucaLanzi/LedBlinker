module LedBlinker {
    @ Component to blink an LED drive by a rate group
    active component Led {

        # One async command/port is required for active components
        # This should be overridden by the developers with a useful command/port

        @ generate an async input port that is invoked by a rategroup and is called run. The port is of Svc.Sched type
        async input port run: Svc.Sched

        @ output port that sends calls to the Gpio Driver
        output port gpioSet: Drv.GpioWrite

        @ generate a command called BLINKING_ON_OFF that is invoked by a rategroup. BLINKING_ON_OFF generates an Fw.On type
        async command BLINKING_ON_OFF(
            onOff: Fw.On @< generate Fw.On type called onOff
        )

        @ declare an event called SetBlinkingState that takes an Fw.On type as an argument and has a severity of activity high. The event should have a format string that says "Set blinking state to {}." where the {} is replaced by the value of the Fw.On type argument.
        event SetBlinkingState(led_state: Fw.On) \
            severity activity high \
            format "Set blinking state to {}."

        event BlinkIntervalSet(interval: U32) \
            severity activity high \
            format "Blink interval set to {} ms."

        event LedState(onOff: Fw.On) \
            severity activity low \
            format "LED state is {}."

        @ telemetry channel to emit BlinkingState
        telemetry BlinkingState: Fw.On


        @ telemetry channel to emit LedTransitions
        telemetry LedTransitions: U64

        @ parameter to set the blink interval for rate group tick
        param BlinkInterval: U32 default 1

        ##############################################################################
        #### Uncomment the following examples to start customizing your component ####
        ##############################################################################

        # @ Example async command
        # async command COMMAND_NAME(param_name: U32)

        # @ Example telemetry counter
        # telemetry ExampleCounter: U64

        # @ Example event
        # event ExampleStateEvent(example_state: Fw.On) severity activity high id 0 format "State set to {}"

        # @ Example port: receiving calls from the rate group
        # sync input port run: Svc.Sched

        # @ Example parameter
        # param PARAMETER_NAME: U32

        ###############################################################################
        # Standard AC Ports: Required for Channels, Events, Commands, and Parameters  #
        ###############################################################################
        @ Port for requesting the current time
        time get port timeCaller

        @ Enables command handling
        import Fw.Command

        @ Enables event handling
        import Fw.Event

        @ Enables telemetry channels handling
        import Fw.Channel

        @ Port to return the value of a parameter
        param get port prmGetOut

        @Port to set the value of a parameter
        param set port prmSetOut

    }
}