#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/utsname.h>

char* get_username()
{
    static char username[256];
    getlogin_r(username, sizeof(username));

    return username;
}

char* get_host()
{
    static char hostname[256];
    gethostname(hostname, sizeof(hostname));

    return hostname;
}

char* get_os()
{
    static char os_name[256];
    char line[256]; 
    FILE* file = fopen("/etc/os-release", "r");
    
    if (file == NULL)
    {
        perror("fopen");
        return NULL;
    }

    while (fgets(line, sizeof(line), file))
    {
        if (strncmp(line, "PRETTY_NAME=", 12) == 0)
        {
            strcpy(os_name, line+12);
            os_name[strcspn(os_name, "\n")] = '\0';

            fclose(file);
            return os_name;
	}
    }
    fclose(file);

    return NULL;
}

void get_mem(int *mem_total, int *mem_used)
{
    int mem_avail = 0;
    char line[256];
    FILE* file = fopen("/proc/meminfo", "r");

    if (file == NULL)
    {
        perror("fopen");
        return;
    }

    while (fgets(line, sizeof(line), file))
    {
        if ( strncmp(line, "MemTotal:", 9) == 0 )
        {
            sscanf(line, "MemTotal: %d", mem_total);
	}

        if ( strncmp(line, "MemAvailable:", 13) == 0 )
	{
	    sscanf(line, "MemAvailable: %d", &mem_avail);
	}
    }

    *mem_used = *mem_total - mem_avail;

    fclose(file);
}

char*
get_kernel()
{
    static struct utsname kernel;

    uname(&kernel);

    return kernel.release;
}

void
print_fetch(char *username, char* hostname, char* os_name, int mem_used, char* kernel)
{
printf(" /\\_/\\   %s@%s\n", username, hostname);
printf("( o.o )  os:     %s\n", os_name);
printf(" > ^ <   ram:    %d MiB\n", mem_used/1024);
printf("         kernel: %s\n", kernel);
}

int
main(void)
{
    char* username;
    char* hostname;
    char* os_name;
    int mem_total = 0;
    int mem_used = 0;
    char* kernel;

    username  = get_username();
    hostname  = get_host();
    os_name   = get_os();
    kernel    = get_kernel();
    
    get_mem(&mem_total, &mem_used);

    print_fetch(username, hostname, os_name, mem_used, kernel);
    return 0;
}
