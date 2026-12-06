OpenDebugMenuListener = PCSX.Events.createEventListener("Keyboard", function(event)
    local is_f10 = event.key == 1073741886 or event.scancode == 68
    if event.action == 1 and is_f10 then
        PCSX.nextTick(function()
            local registers = PCSX.getRegisters()
            PCSX.setGPR(31, registers.pc)
            registers.pc = 0x8005C9D4
            print("PCSX-Redux: opening Ape Escape developer menu")
        end)
    end
end)
