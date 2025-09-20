#ifndef FRAMERATE_HPP
#define FRAMERATE_HPP

#pragma comment (lib, "Winmm.lib")


namespace framerate {
	static inline int fps = 0;
    inline int ticks_to_wait, sleep_resolution;
    inline LARGE_INTEGER next;
    

	inline void initialize() {
        timeBeginPeriod(1);

        HANDLE process = GetCurrentProcess();

        SetPriorityClass(process, HIGH_PRIORITY_CLASS);

        PROCESS_POWER_THROTTLING_STATE power_throttling {
            .Version { PROCESS_POWER_THROTTLING_CURRENT_VERSION },
            .ControlMask { PROCESS_POWER_THROTTLING_EXECUTION_SPEED |
                         PROCESS_POWER_THROTTLING_IGNORE_TIMER_RESOLUTION },
            .StateMask { },
        };
        
        SetProcessInformation(process, ProcessPowerThrottling, &power_throttling, sizeof(PROCESS_POWER_THROTTLING_STATE));
	}


    inline void set_framerate(long long rate) {
        LARGE_INTEGER clock_frequency;

        QueryPerformanceFrequency(&clock_frequency);
        
        ticks_to_wait = (int)(clock_frequency.QuadPart / rate);
        sleep_resolution = (int)(clock_frequency.QuadPart / 1000 * 2);
        
        fps = rate;
    }


	inline void wait() {
        LARGE_INTEGER current_counter;
        auto negative_ticks_to_wait = -ticks_to_wait;

        QueryPerformanceCounter(&current_counter);

        const long long left = next.QuadPart - current_counter.QuadPart;

        if (left > 0) {
            int ticks_left = (int)left;

            while (ticks_left > sleep_resolution) {
                Sleep(1);

                QueryPerformanceCounter(&current_counter);
                ticks_left = (int)(next.QuadPart - current_counter.QuadPart);
            }

            while (ticks_left > 0) {
                Sleep(0);

                QueryPerformanceCounter(&current_counter);
                ticks_left = (int)(next.QuadPart - current_counter.QuadPart);
            }
            int accumulated = std::max(negative_ticks_to_wait, ticks_left);
            next.QuadPart = current_counter.QuadPart + (long long)(ticks_to_wait + accumulated);
        }
        else {
            int accumulated = std::max((long long)negative_ticks_to_wait, left);
            next.QuadPart = current_counter.QuadPart + ticks_to_wait + accumulated;
        }
	}


    inline void destroy() {
        timeEndPeriod(1);
    }
}


#endif // FRAMERATE_HPP