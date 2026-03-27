#include <stdio.h>
#include <stdlib.h>
#include <curl/curl.h>

#define URL "https://raw.githubusercontent.com/Docteur-RS/instructions/refs/heads/main/glm5.txt"

static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp)
{
    (void)userp;
    return fwrite(contents, size, nmemb, stdout);
}

int main(void)
{
    curl_global_init(CURL_GLOBAL_ALL);
    CURL *curl = curl_easy_init();
    
    if (!curl) {
        fprintf(stderr, "Error: curl_easy_init() failed\n");
        return 1;
    }

    curl_easy_setopt(curl, CURLOPT_URL, URL);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode res = curl_easy_perform(curl);
    
    if (res != CURLE_OK) {
        fprintf(stderr, "Error: %s\n", curl_easy_strerror(res));
        curl_easy_cleanup(curl);
        return 1;
    }

    curl_easy_cleanup(curl);
    curl_global_cleanup();
    return 0;
}
