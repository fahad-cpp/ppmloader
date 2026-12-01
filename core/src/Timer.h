#ifndef TIMER
#define TIMER
#include <chrono>
class Timer {
public:
	float dtms=0;
	Timer()
	{
		m_StartTimePoint = std::chrono::high_resolution_clock::now();
		dtms = 0;
	}
	void Stop() {
		auto endTimePoint = std::chrono::high_resolution_clock::now();
		dtms = std::chrono::duration<float,std::chrono::milliseconds::period>(endTimePoint - m_StartTimePoint).count();
	}
private:
	std::chrono::time_point<std::chrono::high_resolution_clock> m_StartTimePoint;
};
#endif