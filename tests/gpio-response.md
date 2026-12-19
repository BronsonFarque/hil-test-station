# GPIO response test

**Purpose** — Verify the station can measure a change in the ESP32 output after an input edge.

Use reference firmware that mirrors an input onto an output. Define the response deadline and observation window before the run. The observation window must exceed the deadline.

1. Start with both signals low and arm capture on the STM32.
2. Generate a rising edge and timestamp it as t0.
3. Capture the first rising response edge as t1. Return the input low after the observation window.
4. Verify the output returns low before the next trial.

| Observation | Verdict |
| --- | --- |
| Response within the deadline | Pass |
| Response after the deadline but within the window | Fail — late |
| No response during the window | Fail — missing |
| Output already high before stimulus | Invalid initial state |

Log the time difference t1 − t0 in microseconds when a response exists. Validate the failure cases with one intentionally delayed response and one suppressed response.
