#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <yaml.h>
#include <curl/curl.h>
#include <time.h>
#include <unistd.h>

#define RANDOMNUMBER 18043323321
#define BASE64_FILE "downloaded_license.txt"
#define DECODED_FILE "licensefile"
#define MAX_LINE_SIZE 255
// Global variables for license details
char *GLOBAL_LICENSE_IP = "192.168.170.191";
char *GLOBAL_LICENSE_PORT = "5001";
char LICENSESVR_IP[30];
int LICENSESVR_PORT = 0;
#define YAML_FILE_UDM "../etc/5gsa/udm.yaml"
#define YAML_FILE_SMSF "config/smsfcfg.yaml"
//#define CONF_FILE_SMSFMAP "/opt/CDOT-hss/bin/smsfmap.conf"
#define CONF_FILE_SMSFMAP "smsfmap.conf"

int download_license(char *LICENSE_URI);
int read_license_config(char *yaml_file, char **license_uri);
size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp);
char *construct_yaml_path(char *path);
void ReadHssConfFile(char *conf_file);
void xor_encrypt_decrypt(char *data, size_t len);
void get_current_date(int *day, int *month, int *year);
int parse_date(const char *date_str, int *day, int *month, int *year);
int is_license_valid(int curr_day, int curr_month, int curr_year,
                     int start_day, int start_month, int start_year,
                     int exp_day, int exp_month, int exp_year);
int decode_base64_licensefile();
int validate_licensefile();




char *construct_yaml_path(char *path)
{
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) == NULL)
    {
        perror("getcwd failed");
        return NULL;
    }

    // Allocate memory for the full path
    char *yaml_file = malloc(strlen(cwd) + strlen(path) + 2); // +2 for '/' and '\0'
    if (yaml_file == NULL)
    {
        perror("malloc failed");
        return NULL;
    }

    // Construct the full path
    snprintf(yaml_file, strlen(cwd) + strlen(path) + 2, "%s/%s", cwd, path);

    return yaml_file;
}
void ReadHssConfFile(char *conf_file)
{
        FILE *fp = NULL;
        char *fname = NULL;
        char buf[MAX_LINE_SIZE];
        char *ptr = NULL, len = 0, *sptr = NULL;
        printf("\nSMSF Config File is : %s\n", conf_file);
        fp = fopen(conf_file, "r");
        if (fp)
        {
                while (ptr = fgets(buf, MAX_LINE_SIZE, fp))
                {
                        if (strncmp(ptr, "#", 1) == 0)
                        {
                                // printf("Ignoring #\n");
                                continue;
                        }
			else if (strncmp(ptr, "LICENSE_SVR_IP", strlen("LICENSE_SVR_IP")) == 0)
                        {
                                sptr = ptr + strlen("LICENSE_SVR_IP") + 1;
                                // mapip = (char *)malloc(strlen(sptr) + 1);
                                len = strlen(sptr);
                                if (sptr[len - 1] == '\n')
                                        sptr[len - 1] = '\0';
                                strcpy(LICENSESVR_IP, sptr);
                        }
		        else if (strncmp(ptr, "LICENSE_SVR_PORT", strlen("LICENSE_SVR_PORT")) == 0)
                                LICENSESVR_PORT = atoi(ptr + strlen("LICENSE_SVR_PORT") + 1);
		}
		fclose(fp);
        }
        if (fname)
        {
                free(fname);
        }
        return;
}

void xor_encrypt_decrypt(char *data, size_t len)
{
    size_t i = 0;
    for (i = 0; i < len; i++)
    {
        data[i] ^= RANDOMNUMBER;
    }
}

void get_current_date(int *day, int *month, int *year)
{
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    *day = tm_info->tm_mday;
    *month = tm_info->tm_mon + 1;
    *year = tm_info->tm_year + 1900;
}

int parse_date(const char *date_str, int *day, int *month, int *year)
{
    return sscanf(date_str, "%d-%d-%d", day, month, year);
}

int is_license_valid(int curr_day, int curr_month, int curr_year,
                     int start_day, int start_month, int start_year,
                     int exp_day, int exp_month, int exp_year)
{
    if (curr_year < start_year || (curr_year == start_year && curr_month < start_month) ||
        (curr_year == start_year && curr_month == start_month && curr_day < start_day))
    {
        printf("License has not started yet. Current date: %02d-%02d-%d, Start date: %02d-%02d-%d\n",
               curr_day, curr_month, curr_year, start_day, start_month, start_year);
        return 0;
    }

    printf("  License Start Date: %02d-%02d-%d\n", start_day, start_month, start_year);
    printf("  License End Date: %02d-%02d-%d\n", exp_day, exp_month, exp_year);

    if (exp_year > curr_year || (exp_year == curr_year && exp_month > curr_month) ||
        (exp_year == curr_year && exp_month == curr_month && exp_day >= curr_day))
    {
        return 1;
    }

    printf("License has expired.\n");
    return 0;
}

int decode_base64_licensefile()
{
    char command[256];
    snprintf(command, sizeof(command), "base64 -d %s > %s", BASE64_FILE, DECODED_FILE);
    return system(command);
}

int validate_licensefile()
{
    FILE *fp = fopen(DECODED_FILE, "r");
    if (fp == NULL)
    {
        printf("License file not found.\n");
        return 1;
    }

    char subscribers[50], start_date[30], end_date[30];
    if (fgets(subscribers, sizeof(subscribers), fp) == NULL ||
        fgets(start_date, sizeof(start_date), fp) == NULL ||
        fgets(end_date, sizeof(end_date), fp) == NULL)
    {
        printf("Invalid license file format.\n");
        fclose(fp);
        return 1;
    }
    fclose(fp);

    subscribers[strcspn(subscribers, "\n")] = 0;
    start_date[strcspn(start_date, "\n")] = 0;
    end_date[strcspn(end_date, "\n")] = 0;

    xor_encrypt_decrypt(subscribers, strlen(subscribers));
    xor_encrypt_decrypt(start_date, strlen(start_date));
    xor_encrypt_decrypt(end_date, strlen(end_date));

    int curr_day, curr_month, curr_year, start_day, start_month, start_year;
    int exp_day, exp_month, exp_year;
    get_current_date(&curr_day, &curr_month, &curr_year);

    if (parse_date(start_date, &start_day, &start_month, &start_year) != 3)
    {
        printf("Invalid start date format: %s\n", start_date);
        return 1;
    }

    if (parse_date(end_date, &exp_day, &exp_month, &exp_year) != 3)
    {
        printf("Invalid end date format: %s\n", end_date);
        return 1;
    }

    printf("Subscribers: %s\n", subscribers);
    return is_license_valid(curr_day, curr_month, curr_year, start_day, start_month, start_year,
                            exp_day, exp_month, exp_year)
               ? 0
               : 1;
}

size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp)
{
    return fwrite(contents, size, nmemb, (FILE *)userp);
}

int download_license(char *LICENSE_URI)
{
    CURL *curl;
    CURLcode res;
    FILE *fp;

    printf("LICENSE_URI %s", LICENSE_URI);
    if (LICENSE_URI == NULL)
    {
        fprintf(stderr, "License URI is NULL\n");
        return 1;
    }

    curl = curl_easy_init();
    if (!curl)
    {
        fprintf(stderr, "Failed to initialize curl.\n");
        return 1;
    }

    fp = fopen(BASE64_FILE, "wb");
    if (fp == NULL)
    {
        fprintf(stderr, "Failed to open file for writing: %s\n", BASE64_FILE);
        curl_easy_cleanup(curl);
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, LICENSE_URI);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_HTTP_VERSION, CURL_HTTP_VERSION_2);

    res = curl_easy_perform(curl);
    if (res != CURLE_OK)
    {
        fprintf(stderr, "Curl failed: %s\n", curl_easy_strerror(res));
        fclose(fp);
        curl_easy_cleanup(curl);
        return 1;
    }

    fclose(fp);
    curl_easy_cleanup(curl);
    printf("License downloaded successfully to %s\n", BASE64_FILE);
    return 0;
}

int read_license_config(char *yaml_file, char **license_uri)
{
    FILE *file = fopen(yaml_file, "r");
    if (!file)
    {
        fprintf(stderr, "Error opening YAML file: %s\n", yaml_file);
        return 1;
    }

    yaml_parser_t parser;
    yaml_event_t event;

    if (!yaml_parser_initialize(&parser))
    {
        fprintf(stderr, "Failed to initialize YAML parser\n");
        fclose(file);
        return 1;
    }
    yaml_parser_set_input_file(&parser, file);

    int in_configuration_section = 0;
    char *license_ip = NULL;
    char *license_port = NULL;

    while (1)
    {
        if (!yaml_parser_parse(&parser, &event))
        {
            fprintf(stderr, "Parser error: %d\n", parser.error);
            break;
        }

        if (event.type == YAML_SCALAR_EVENT)
        {
            if (strcmp((char *)event.data.scalar.value, "configuration") == 0)
            {
                in_configuration_section = 1;
            }
            else if (in_configuration_section && strcmp((char *)event.data.scalar.value, "licenseSvrIp") == 0)
            {
                if (!yaml_parser_parse(&parser, &event) || event.type != YAML_SCALAR_EVENT)
                {
                    fprintf(stderr, "Error parsing licenseSvrIp value\n");
                    break;
                }
                license_ip = strdup((char *)event.data.scalar.value);
            }
            else if (in_configuration_section && strcmp((char *)event.data.scalar.value, "licenseSvrPort") == 0)
            {
                if (!yaml_parser_parse(&parser, &event) || event.type != YAML_SCALAR_EVENT)
                {
                    fprintf(stderr, "Error parsing licenseSvrPort value\n");
                    break;
                }
                license_port = strdup((char *)event.data.scalar.value);
            }
        }
        else if (event.type == YAML_MAPPING_END_EVENT)
        {
            if (in_configuration_section)
            {
                in_configuration_section = 0;
            }
        }
        else if (event.type == YAML_STREAM_END_EVENT)
        {
            yaml_event_delete(&event);
            break;
        }

        yaml_event_delete(&event);
    }

    yaml_parser_delete(&parser);
    fclose(file);

    if (!license_ip || !license_port)
    {
        fprintf(stderr, "licenseSvrIp or licenseSvrPort not found in YAML file\n");
        free(license_ip);
        free(license_port);
        return 1;
    }

    // Construct the URI
    size_t uri_length = strlen(license_ip) + strlen(license_port) + 10; // "https://:" = 7 + 1 null terminator + ':'
    *license_uri = (char *)malloc(uri_length);
    if (!*license_uri)
    {
        fprintf(stderr, "Memory allocation failed for license URI\n");
        free(license_ip);
        free(license_port);
        return 1;
    }
    snprintf(*license_uri, uri_length, "https://%s:%s", license_ip, license_port);

    // Free temporary strings
    free(license_ip);
    free(license_port);

    return 0;
}



int main(int argc, char *argv[])
{
    char *LICENSE_IP = NULL;
    char *LICENSE_PORT = NULL;
    char *LICENSE_URI = NULL;
    char LICENSE_URI1[60]={0};
    char *yaml_file = NULL;
    if (argc < 2)
    {
        fprintf(stderr, "Usage: %s <process_name>\n", argv[0]);
        return 1;
    }
    int process_name = atoi(argv[1]);

    if (process_name == 1 || process_name == 2)
    {
        if(process_name ==1)
        yaml_file = construct_yaml_path(YAML_FILE_UDM);
        else yaml_file = construct_yaml_path(YAML_FILE_SMSF);
        if (yaml_file == NULL)
        {
            fprintf(stderr, "Failed to construct YAML file path\n");
            return 1;
        }
        printf("YAML File Path: %s\n", yaml_file);

        printf("Process Name: %d\n", process_name);

        // Read license details from YAML file
        if (read_license_config(yaml_file, &LICENSE_URI) != 0)
        {
            fprintf(stderr, "Failed to read configuration from YAML file\n");
            return 1;
        }
        // Use the URI for license download
    	if (download_license(LICENSE_URI) != 0)
    	{
        	fprintf(stderr, "Failed to download license\n");
    	    return 1;
    	}
    }
    else if(process_name==3)
    {
	ReadHssConfFile(CONF_FILE_SMSFMAP);
	//printf("\nLicense Server IP: %s License Server Port: %d", LICENSESVR_IP, LICENSESVR_PORT);
	snprintf(LICENSE_URI1, 60, "https://%s:%d/license", LICENSESVR_IP, LICENSESVR_PORT);
    	// Use the URI for license download
    	if (download_license(LICENSE_URI1) != 0)
    	{
        	fprintf(stderr, "Failed to download license\n");
	        return 1;
    	}
    }
    else
    {
        fprintf(stderr, "Please provide valid input (1,2 or 3)\n");
            return 1;
    }

    if (decode_base64_licensefile() != 0)
    {
        fprintf(stderr, "Failed to decode base64 license\n");
        return 1;
    }

    return validate_licensefile();
}
