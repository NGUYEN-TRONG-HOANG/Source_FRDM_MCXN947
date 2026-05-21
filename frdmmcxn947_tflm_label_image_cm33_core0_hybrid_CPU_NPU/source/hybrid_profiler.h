//#ifndef HYBRID_PROFILER_H_
//#define HYBRID_PROFILER_H_
//
//#include <stdint.h>
//
//#ifdef __cplusplus
//extern "C" {
//#endif
//
//void profiler_init(void);
//void profiler_reset(void);
//
//uint32_t profiler_now_cycles(void);
//uint32_t profiler_cycles_to_us(uint32_t cycles);
//
//void profiler_add_npu_total(uint32_t us);
//void profiler_add_npu_allocate(uint32_t us);
//void profiler_add_npu_invoke(uint32_t us);
//void profiler_add_cpu_add(uint32_t us);
//
//void profiler_inc_npu_count(void);
//void profiler_inc_cpu_add_count(void);
//
///*
// * Print summary normalized by number of benchmark runs.
// *
// * bench_runs:
// *   number of measured frames
// *
// * bench_total_us:
// *   wall-clock time of the full benchmark loop
// */

#ifndef HYBRID_PROFILER_H_
#define HYBRID_PROFILER_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void profiler_init(void);
void profiler_reset(void);

uint32_t profiler_now_cycles(void);
uint32_t profiler_cycles_to_us(uint32_t cycles);
uint32_t profiler_get_clock_hz(void);

void profiler_add_npu_total(uint32_t us);
void profiler_add_npu_allocate(uint32_t us);
void profiler_add_npu_invoke(uint32_t us);
void profiler_inc_npu_count(void);

void profiler_add_cpu_add(uint32_t us);
void profiler_inc_cpu_add_count(void);

uint32_t profiler_get_npu_total_us(void);
uint32_t profiler_get_npu_allocate_us(void);
uint32_t profiler_get_npu_invoke_us(void);
uint32_t profiler_get_npu_count(void);

uint32_t profiler_get_cpu_add_us(void);
uint32_t profiler_get_cpu_add_count(void);

void profiler_print_summary(uint32_t runs, uint32_t all_us);

#ifdef __cplusplus
}
#endif

#endif /* HYBRID_PROFILER_H_ */
//void profiler_print_summary(uint32_t bench_runs, uint32_t bench_total_us);
//
//#ifdef __cplusplus
//}
//#endif
//
//#endif
