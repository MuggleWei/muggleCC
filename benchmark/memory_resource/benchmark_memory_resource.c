#include "muggle/c/muggle_c.h"
#include "muggle_benchmark/muggle_benchmark.h"

void *memory_resource_alloc(void *pool, size_t block_size)
{
	return muggle_memory_res_alloc((muggle_memory_resource_t *)pool,
								   block_size);
}

void memory_resource_free(void *pool, void *data)
{
	MUGGLE_UNUSED(pool);
	MUGGLE_UNUSED(data);
}

void benchmark_memory_resource(muggle_benchmark_config_t *config,
							   const char *name)
{
	// initialize memory pool
	size_t nbytes = config->capacity * config->block_size;
	nbytes =
		MUGGLE_ROUND_UP_POW_OF_2_MUL(nbytes, MUGGLE_MEMORY_RES_PAGE_SIZE_2MB);

	muggle_memory_res_flags_t flags;
	memset(&flags, 0, sizeof(flags));
	flags.mem_type = MUGGLE_MEMORY_RES_TYPE_HUGE_PRIVATE;
	flags.populate_type = MUGGLE_MEMORY_RES_POPULATE_WRITE;

	muggle_memory_resource_t res;
	if (!muggle_memory_res_init(&res, nbytes, flags.val, NULL, 0)) {
		LOG_ERROR("failed init memory resource");
		exit(EXIT_FAILURE);
	}

	// initialize benchmark memory pool handle
	muggle_benchmark_mempool_t benchmark;
	muggle_benchmark_mempool_init(&benchmark, config, 0, (void *)&res,
								  memory_resource_alloc, memory_resource_free);
	// run
	muggle_benchmark_mempool_run(&benchmark);

	// generate report
	muggle_benchmark_mempool_gen_report(&benchmark, name);

	// destroy benchmark memory pool handle
	muggle_benchmark_mempool_destroy(&benchmark);

	// destroy memory pool
	muggle_memory_res_destroy(&res);
}

int main(int argc, char *argv[])
{
	// initialize log
	muggle_log_simple_init(MUGGLE_LOG_LEVEL_INFO, MUGGLE_LOG_LEVEL_INFO);

	// initialize benchmark config
	muggle_benchmark_config_t config;
	muggle_benchmark_config_parse_cli(&config, argc, argv);

	// force set producer 1 and consumer 1
	config.producer = 1;
	config.consumer = 1;
	config.block_size = 0;

	muggle_benchmark_config_output(&config);

	MUGGLE_LOG_INFO("--------------------------------------------------------");
	MUGGLE_LOG_INFO("run memory resource - block size: 128");
	config.block_size = 128;
	benchmark_memory_resource(&config, "memory_resource_128");

	MUGGLE_LOG_INFO("--------------------------------------------------------");
	MUGGLE_LOG_INFO("run memory resource - block size: 256");
	config.block_size = 256;
	benchmark_memory_resource(&config, "memory_resource_256");

	MUGGLE_LOG_INFO("--------------------------------------------------------");
	MUGGLE_LOG_INFO("run memory resource - block size: 512");
	config.block_size = 512;
	benchmark_memory_resource(&config, "memory_resource_512");

	MUGGLE_LOG_INFO("--------------------------------------------------------");
	MUGGLE_LOG_INFO("run memory resource - block size: 1024");
	config.block_size = 1024;
	benchmark_memory_resource(&config, "memory_resource_1024");

	MUGGLE_LOG_INFO("--------------------------------------------------------");
	MUGGLE_LOG_INFO("run memory resource - block size: 4096");
	config.block_size = 4096;
	benchmark_memory_resource(&config, "memory_resource_4096");

	return 0;
}
