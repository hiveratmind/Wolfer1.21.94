#include "FileUtil.h"

std::string FileUtil::getRoamingStatePath() {
    char* appDataPath = nullptr;
    size_t len = 0;
    if (_dupenv_s(&appDataPath, &len, "AppData") == 0 && appDataPath != nullptr) {
        std::string RoamingStatePath = std::string(appDataPath) + "\\..\\Local\\Packages\\Microsoft.MinecraftUWP_8wekyb3d8bbwe\\RoamingState\\";
        free(appDataPath); // Free the allocated memory
        return RoamingStatePath;
    }
    return ""; // Return an empty string if the environment variable is not found
}

std::string FileUtil::getClientPath() {
	static std::string ClientPath = getRoamingStatePath() + "Cookie\\";
	return ClientPath;
}

#include <urlmon.h>
#pragma comment(lib, "urlmon.lib")

bool FileUtil::DownloadImage(const std::string& url, const std::string& filename) {
    std::string fullPath = getClientPath() + filename;
    HRESULT hr = URLDownloadToFileA(nullptr, url.c_str(), fullPath.c_str(), 0, nullptr);
    return SUCCEEDED(hr);
}

#include <windows.h>
#include <thread>
#include <iostream>
#pragma comment(lib, "winmm.lib")   
#pragma comment(lib, "urlmon.lib")  


void PlayWithMCI(const std::string& filePath, bool loop) {
    // Stop and close any previously playing sound
    mciSendStringA("close sound", NULL, 0, NULL);

    // Open the new sound file
    std::string openCommand = "open \"" + filePath + "\" type waveaudio alias sound";
    mciSendStringA(openCommand.c_str(), NULL, 0, NULL);

    // Play (optionally loop)
    std::string playCommand = "play sound";
    if (loop) {
        playCommand += " repeat";
    }
    mciSendStringA(playCommand.c_str(), NULL, 0, NULL);
}

void FileUtil::PlaySoundFromUrl(const std::string& url, float volume, bool loop) {
    std::thread([url, volume, loop]() {
        // Generate a unique temporary file name
        std::string fileName = "sound_" + std::to_string(time(0)) + ".wav";

        // Get TEMP directory safely using _dupenv_s
        char* tempPathC = nullptr;
        size_t len = 0;
        std::string tempPath;
        if (_dupenv_s(&tempPathC, &len, "TEMP") == 0 && tempPathC != nullptr) {
            tempPath = tempPathC;
            free(tempPathC);
        } else {
            std::cerr << "Failed to get TEMP path.\n";
            return;
        }

        std::string filePath = tempPath + "\\" + fileName;

        // Download the file if it doesn't already exist
        if (GetFileAttributesA(filePath.c_str()) == INVALID_FILE_ATTRIBUTES) {
            std::cout << "Downloading file from: " << url << std::endl;
            HRESULT hr = URLDownloadToFileA(nullptr, url.c_str(), filePath.c_str(), 0, nullptr);
            if (FAILED(hr)) {
                std::cerr << "Failed to download file: " << url << std::endl;
                return;
            }
        }

        // Play the downloaded sound
        PlayWithMCI(filePath, loop);
    }).detach();
}