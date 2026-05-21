#ifndef MEMORY_PROBE_H_
#define MEMORY_PROBE_H_

#ifdef __cplusplus
extern "C" {
#endif

void memory_probe_stack_init(void);
void memory_probe_stack_report(void);

#ifdef __cplusplus
}
#endif

#endif /* MEMORY_PROBE_H_ */