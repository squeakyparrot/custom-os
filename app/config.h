/**
 * @file config.h
 *
 * @brief User configuration, defines macros in the form CONFIG_???
 *
 * @warning NO kernel code should include the user defined app/config.h
 *          instead the kernel should include the validated shadowing config
 *          kernel/config.h
 */
#ifndef H_APP_CONFIG_H_
#define H_APP_CONFIG_H_

/* TODO document all the possible CONFIG_FOO options and
 * default values somewhere */
#define CONFIG_MAX_TASKS 8

#endif /* H_APP_CONFIG_H_ */