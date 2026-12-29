//
// By using this Software, you are accepting original [LZMA SDK] and MIT license below:
//
// The MIT License (MIT)
//
// Copyright (c) 2015 - 2024 Oleh Kulykov <olehkulykov@gmail.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
// THE SOFTWARE.
//


#include <thread>
#include <set>
#include <string>

#include "plzma_public_tests.hpp"

#include "../test_files/file__1_7z.h"

using namespace plzma;

static void dummy_free_callback(void * LIBPLZMA_NULLABLE p) {
    // do nothing
}

#if defined(LIBPLZMA_OS_WINDOWS)
static void dummy_extract_wide_callback(void * LIBPLZMA_NULLABLE context,
                                        const wchar_t * LIBPLZMA_NONNULL wide_path,
                                        const double progress) {
    std::wcout << L"Extracting: " << wide_path << L", progress: " << progress << std::endl;
}
#else
static void dummy_extract_utf8_callback(void * LIBPLZMA_NULLABLE context,
                                        const char * LIBPLZMA_NONNULL utf8_path,
                                        const double progress) {
    std::flush(std::cout) << "Extracting: " << utf8_path << ", progress: " << progress << std::endl;
}
#endif

class TestProgressDelegate : public ProgressDelegate {
public:
    virtual void onProgress(void * LIBPLZMA_NULLABLE context, const String & path, const double progress) override final {
#if defined(LIBPLZMA_OS_WINDOWS)
        std::wcout << L"Extracting: " << path.wide() << L", progress: " << progress << std::endl;
#else
        std::flush(std::cout) << "Extracting: " << path.utf8() << ", progress: " << progress << std::endl;
#endif
    }
    virtual ~TestProgressDelegate() { }
};

static TestProgressDelegate * _progressDelegate = new TestProgressDelegate();

int test_plzma_extract_test1(void) {
#if !defined(LIBPLZMA_NO_CRYPTO)
    auto stream = makeSharedInStream(FILE__1_7z_PTR, FILE__1_7z_SIZE, &dummy_free_callback);
    auto decoder = makeSharedDecoder(stream, plzma_file_type_7z, plzma_context{nullptr, nullptr});
    decoder->setPassword("1234");
    decoder->open();
    PLZMA_TESTS_ASSERT(decoder->count() == 5)
    decoder->setProgressDelegate(_progressDelegate);
    PLZMA_TESTS_ASSERT(decoder->test() == true)
#endif
    
    return 0;
}

int test_plzma_extract_test2(void) {
#if !defined(LIBPLZMA_NO_C_BINDINGS)
    plzma_in_stream stream = plzma_in_stream_create_with_memory(FILE__1_7z_PTR, FILE__1_7z_SIZE, &dummy_free_callback);
    plzma_decoder decoder = plzma_decoder_create(&stream, plzma_file_type_7z, plzma_context{nullptr, nullptr});
    plzma_in_stream_release(&stream);
    plzma_decoder_set_password_utf8_string(&decoder, "1234");
#if defined(LIBPLZMA_OS_WINDOWS)
    plzma_decoder_set_progress_delegate_wide_callback(&decoder, &dummy_extract_wide_callback);
#else
    plzma_decoder_set_progress_delegate_utf8_callback(&decoder, &dummy_extract_utf8_callback);
#endif
    plzma_decoder_open(&decoder);
    PLZMA_TESTS_ASSERT(plzma_decoder_count(&decoder) == 5)
    PLZMA_TESTS_ASSERT(plzma_decoder_test(&decoder) == true)
    plzma_decoder_release(&decoder);
#endif // !LIBPLZMA_NO_C_BINDINGS
    
    return 0;
}

int test_plzma_extract_test3(void) {
//    //Path path("");
//    //InStream * stream = inStreamCreate(path);
//    //InStream * stream = inStreamCreate(FILE__lzma1900_7z_PTR, FILE__lzma1900_7z_SIZE, &dummy_free_callback);
//    InStream * stream = inStreamCreate(FILE__lzma_7z_PTR, FILE__lzma_7z_SIZE, &dummy_free_callback);
//    const Error * error = stream->error();
//    PLZMA_TESTS_ASSERT(error == nullptr)
//    CLZMA_RELEASE_CLEAN(error)
//    Decoder * decoder = decoderCreate(stream);
//    CLZMA_RELEASE_CLEAN(stream)
//    error = decoder->error();
//    PLZMA_TESTS_ASSERT(error == nullptr)
//    CLZMA_RELEASE_CLEAN(error)
//    PLZMA_TESTS_ASSERT(decoder->setPassword("1234") == true)
//    PLZMA_TESTS_ASSERT(decoder->open() == true)
//
//    ItemOutStreamMap * map = ItemOutStreamMap::create();
//    PLZMA_TESTS_ASSERT(map != nullptr)
//    for (plzma_size_t i = 0, n = decoder->itemsCount(); i < n; i++) {
//        const Item * item = decoder->createItemAt(i);
//        PLZMA_TESTS_ASSERT(item != nullptr)
//        OutStream * outStream = outStreamCreateMemoryStream();
//        PLZMA_TESTS_ASSERT(outStream != nullptr)
//        PLZMA_TESTS_ASSERT(map->add(item, outStream) == true)
//        CLZMA_RELEASE_CLEAN(item)
//        CLZMA_RELEASE_CLEAN(outStream)
//    }
//
//#if defined(LIBPLZMA_OS_WINDOWS)
//    decoder->setProgressCallback(dummy_extract_wide_callback);
//#else
//    decoder->setProgressCallback(dummy_extract_utf8_callback);
//#endif
//    time_t t = time(nullptr);
//    std::flush(std::cout) << t << " Start extracting ... \n";
//    bool extracted = false;
//    std::thread thread([&](){
//        decoder->retain();
//        extracted = decoder->extract(map);
//        decoder->release();
//    });
//    thread.join();
//    PLZMA_TESTS_ASSERT(extracted == true)
//    std::flush(std::cout) << time(nullptr) - t << " Extracting done.\n";
//    for (plzma_size_t i = 0, n = map->size(); i < n; i++) {
//        const auto pair = map->at(i);
//        PLZMA_TESTS_ASSERT(pair.first->size() == pair.second->size())
//        PLZMA_TESTS_ASSERT(pair.second->memory() != nullptr)
//    }
//
//    CLZMA_RELEASE_CLEAN(map)
//    error = decoder->error();
//    PLZMA_TESTS_ASSERT(error == nullptr)
//    CLZMA_RELEASE_CLEAN(error)
//    CLZMA_RELEASE_CLEAN(decoder)
    
    return 0;
}

int test_plzma_extract_test4(void) {
#if !defined(LIBPLZMA_NO_CRYPTO)
    auto stream = makeSharedInStream(FILE__1_7z_PTR, FILE__1_7z_SIZE, &dummy_free_callback);
    auto decoder = makeSharedDecoder(stream, plzma_file_type_7z, plzma_context{nullptr, nullptr});
    decoder->setPassword("1234");
    PLZMA_TESTS_ASSERT(decoder->open() == true);
    PLZMA_TESTS_ASSERT(decoder->count() == 5)
    decoder->setProgressDelegate(_progressDelegate);
    Path extractPath = Path::tmpPath();
    PLZMA_TESTS_ASSERT(extractPath.exists() == true);
    extractPath.appendRandomComponent();
    PLZMA_TESTS_ASSERT(extractPath.createDir(true) == true);
    std::flush(std::cout) << "Tmp extract path: " << extractPath.utf8() << std::endl;
    PLZMA_TESTS_ASSERT(decoder->extract(extractPath) == true);
    PLZMA_TESTS_ASSERT(extractPath.remove() == true);
#endif
    
    return 0;
}

int test_plzma_extract_broken_input_stream1(void) {
//    Path path;
//    InStream * stream = inStreamCreate(path);
//    PLZMA_TESTS_ASSERT(path.size() == 0)
//    const Error * error = stream->error();
//    PLZMA_TESTS_ASSERT(error != nullptr)
//    CLZMA_RELEASE_CLEAN(error)
//    CLZMA_RELEASE_CLEAN(stream)
//
//    stream = inStreamCreate("", 0);
//    error = stream->error();
//    PLZMA_TESTS_ASSERT(error != nullptr)
//    CLZMA_RELEASE_CLEAN(error)
//    CLZMA_RELEASE_CLEAN(stream)
//
//    uint8_t * streamMem = nullptr;
//    stream = inStreamCreate(streamMem, 0, dummy_free_callback);
//    error = stream->error();
//    PLZMA_TESTS_ASSERT(error != nullptr)
//    CLZMA_RELEASE_CLEAN(error)
//    CLZMA_RELEASE_CLEAN(stream)
    return 0;
}

int test_plzma_extract_broken_input_stream2(void) {
//#if !defined(LIBPLZMA_NO_C_BINDINGS)
//    plzma_path * path = plzma_path_create_with_utf8_string("");
//    plzma_in_stream * stream = plzma_in_stream_create_with_path(path);
//    plzma_path_release(path);
//    PLZMA_TESTS_ASSERT(plzma_path_size(path) == 0)
//    const plzma_error * error = plzma_in_stream_error(stream);
//    PLZMA_TESTS_ASSERT(error != nullptr)
//    plzma_error_release(error);
//    plzma_in_stream_release(stream);
//    
//    stream = plzma_in_stream_create_with_memory_copy("", 0);
//    error = plzma_in_stream_error(stream);
//    PLZMA_TESTS_ASSERT(error != nullptr)
//    plzma_error_release(error);
//    plzma_in_stream_release(stream);
//    
//    uint8_t * streamMem = nullptr;
//    stream = plzma_in_stream_create_with_memory(streamMem, 0, dummy_free_callback);
//    error = plzma_in_stream_error(stream);
//    PLZMA_TESTS_ASSERT(error != nullptr)
//    plzma_error_release(error);
//    plzma_in_stream_release(stream);
//#endif // !LIBPLZMA_NO_C_BINDINGS    
    return 0;
}

int test_plzma_extract_test_settings(void) {
    PLZMA_TESTS_ASSERT(plzma_stream_read_size() > 0)
    PLZMA_TESTS_ASSERT(plzma_stream_write_size() > 0)
    PLZMA_TESTS_ASSERT(plzma_decoder_read_size() > 0)
    PLZMA_TESTS_ASSERT(plzma_decoder_write_size() > 0)
    return 0;
}

static uint32_t crc32_of(const uint8_t * data, const size_t size) {
    uint32_t crc = 0xFFFFFFFF;
    for (size_t i = 0; i < size; i++) {
        crc ^= data[i];
        for (int bit = 0; bit < 8; bit++) {
            crc = (crc >> 1) ^ (0xEDB88320 & (0 - (crc & 1)));
        }
    }
    return ~crc;
}

static bool replace_utf16_unit(uint8_t * header, const size_t size, const uint8_t placeholder, const uint8_t next, const uint16_t unit) {
    for (size_t i = 0; i + 4 <= size; i++) {
        if (header[i] == placeholder && header[i + 1] == 0 && header[i + 2] == next && header[i + 3] == 0) {
            header[i] = static_cast<uint8_t>(unit & 0xFF);
            header[i + 1] = static_cast<uint8_t>(unit >> 8);
            return true;
        }
    }
    return false;
}

static size_t count_dir_entries(const Path & path) {
    size_t count = 0;
    auto it = path.openDir();
    while (it->next()) {
        count++;
    }
    it->close();
    return count;
}

class ProgressPathsDelegate final : public ProgressDelegate {
public:
    std::set<std::string> paths;
    virtual void onProgress(void * LIBPLZMA_NULLABLE context, const String & path, const double progress) override final {
        paths.insert(path.utf8());
    }
};

static int read_first_byte(const Path & path) {
    FILE * file = path.openFile("rb");
    if (!file) {
        return EOF;
    }
    const int byte = fgetc(file);
    fclose(file);
    return byte;
}

static plzma_size_t last_item_index(const SharedPtr<Decoder> & decoder, const char * path) {
    plzma_size_t index = 0;
    for (plzma_size_t i = 0, n = decoder->count(); i < n; i++) {
        const auto item = decoder->itemAt(i);
        if (strcmp(item->path().utf8(), path) == 0) {
            index = item->index();
        }
    }
    return index;
}

int test_plzma_extract_lone_surrogate_names_to_separate_files(void) {
    if (sizeof(wchar_t) != sizeof(uint32_t)) {
        return 0;
    }
    auto outStream = makeSharedOutStream();
    auto encoder = makeSharedEncoder(outStream, plzma_file_type_7z, plzma_method_LZMA2);
    encoder->setShouldCompressHeader(false);
    encoder->add(makeSharedInStream("1", 1), "aX.txt");
    encoder->add(makeSharedInStream("2", 1), "aY.txt");
    encoder->add(makeSharedInStream("3", 1), "Q/f.txt");
    encoder->add(makeSharedInStream("4", 1), "R/f.txt");
    encoder->add(makeSharedInStream("5", 1), "b\xEF\xBF\xBD.txt");
    encoder->add(makeSharedInStream("6", 1), "bZ.txt");
    PLZMA_TESTS_ASSERT(encoder->open() == true)
    PLZMA_TESTS_ASSERT(encoder->compress() == true)
    auto content = outStream->copyContent();
    uint8_t * archive = static_cast<uint8_t *>(content.first);
    uint64_t headerOffset = 0, headerSize = 0;
    memcpy(&headerOffset, archive + 12, sizeof(uint64_t));
    memcpy(&headerSize, archive + 20, sizeof(uint64_t));
    PLZMA_TESTS_ASSERT(32 + headerOffset + headerSize == content.second)
    uint8_t * header = archive + 32 + headerOffset;
    const size_t size = static_cast<size_t>(headerSize);
    PLZMA_TESTS_ASSERT(replace_utf16_unit(header, size, 'X', '.', 0xD83D) == true)
    PLZMA_TESTS_ASSERT(replace_utf16_unit(header, size, 'Y', '.', 0xD83E) == true)
    PLZMA_TESTS_ASSERT(replace_utf16_unit(header, size, 'Q', '/', 0xD83D) == true)
    PLZMA_TESTS_ASSERT(replace_utf16_unit(header, size, 'R', '/', 0xD83E) == true)
    PLZMA_TESTS_ASSERT(replace_utf16_unit(header, size, 'Z', '.', 0xD83D) == true)
    const uint32_t headerCrc = crc32_of(header, size);
    memcpy(archive + 28, &headerCrc, sizeof(uint32_t));
    const uint32_t startHeaderCrc = crc32_of(archive + 12, 20);
    memcpy(archive + 8, &startHeaderCrc, sizeof(uint32_t));
    
    auto decoder = makeSharedDecoder(makeSharedInStream(static_cast<const void *>(archive), content.second), plzma_file_type_7z);
    PLZMA_TESTS_ASSERT(decoder->open() == true)
    const auto fileIndex = last_item_index(decoder, "a\xEF\xBF\xBD.txt");
    const auto folderFileIndex = last_item_index(decoder, "\xEF\xBF\xBD/f.txt");
    const auto bFileIndex = last_item_index(decoder, "b\xEF\xBF\xBD.txt");
    char secondFileName[64], secondFolderFileName[64], secondBFileName[64];
    snprintf(secondBFileName, 64, "b\xEF\xBF\xBD_%lu.txt", static_cast<unsigned long>(bFileIndex));
    snprintf(secondFileName, 64, "a\xEF\xBF\xBD_%lu.txt", static_cast<unsigned long>(fileIndex));
    snprintf(secondFolderFileName, 64, "\xEF\xBF\xBD/f_%lu.txt", static_cast<unsigned long>(folderFileIndex));
    Path extractPath = Path::tmpPath();
    extractPath.appendRandomComponent();
    PLZMA_TESTS_ASSERT(extractPath.createDir(true) == true)
#if !defined(LIBPLZMA_NO_PROGRESS)
    ProgressPathsDelegate progressPaths;
    decoder->setProgressDelegate(&progressPaths);
#endif
    PLZMA_TESTS_ASSERT(decoder->extract(extractPath) == true)
#if !defined(LIBPLZMA_NO_PROGRESS)
    decoder->setProgressDelegate(nullptr);
#endif
    const bool firstFileExists = extractPath.appending("a\xEF\xBF\xBD.txt").exists();
    const bool secondFileExists = extractPath.appending(secondFileName).exists();
    const bool firstFolderFileExists = extractPath.appending("\xEF\xBF\xBD/f.txt").exists();
    const bool secondFolderFileExists = extractPath.appending(secondFolderFileName).exists();
    const int firstBFileByte = read_first_byte(extractPath.appending("b\xEF\xBF\xBD.txt"));
    const int secondBFileByte = read_first_byte(extractPath.appending(secondBFileName));
    const size_t entriesCountAfterFirstExtract = count_dir_entries(extractPath);
    PLZMA_TESTS_ASSERT(decoder->extract(extractPath) == true)
    const size_t entriesCountAfterSecondExtract = count_dir_entries(extractPath);
    PLZMA_TESTS_ASSERT(extractPath.remove() == true)
    PLZMA_TESTS_ASSERT(firstFileExists == true)
    PLZMA_TESTS_ASSERT(secondFileExists == true)
    PLZMA_TESTS_ASSERT(firstFolderFileExists == true)
    PLZMA_TESTS_ASSERT(secondFolderFileExists == true)
    PLZMA_TESTS_ASSERT(entriesCountAfterSecondExtract == entriesCountAfterFirstExtract)
    PLZMA_TESTS_ASSERT((firstBFileByte == '5' && secondBFileByte == '6') || (firstBFileByte == '6' && secondBFileByte == '5'))
#if !defined(LIBPLZMA_NO_PROGRESS)
    PLZMA_TESTS_ASSERT(progressPaths.paths.size() == 6)
#endif
    return 0;
}

#if !defined(LIBPLZMA_NO_CRYPTO)
static const uint8_t kEmojiPassword7z[] = {
    0x37, 0x7A, 0xBC, 0xAF, 0x27, 0x1C, 0x00, 0x04, 0xF5, 0xC5, 0xAE, 0xF2, 0x10, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x3C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x1B, 0xE7, 0x79, 0xE9,
    0xAE, 0xE3, 0xF2, 0xD4, 0x96, 0x5B, 0x09, 0x24, 0xFC, 0x64, 0x94, 0xF3, 0x07, 0xF4, 0x19, 0x59,
    0x01, 0x04, 0x06, 0x00, 0x01, 0x09, 0x10, 0x00, 0x07, 0x0B, 0x01, 0x00, 0x01, 0x24, 0x06, 0xF1,
    0x07, 0x01, 0x0A, 0x53, 0x07, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x0C, 0x08, 0x00,
    0x08, 0x0A, 0x01, 0x6F, 0xBC, 0xCF, 0xE0, 0x00, 0x00, 0x05, 0x01, 0x11, 0x0D, 0x00, 0x61, 0x00,
    0x2E, 0x00, 0x74, 0x00, 0x78, 0x00, 0x74, 0x00, 0x00, 0x00, 0x00, 0x00
};

template<typename T>
static bool extracts_emoji_password_archive(const T * password) {
    auto decoder = makeSharedDecoder(makeSharedInStream(kEmojiPassword7z, sizeof(kEmojiPassword7z)), plzma_file_type_7z);
    decoder->setPassword(password);
    if (decoder->open() == false) {
        return false;
    }
    auto items = makeShared<ItemOutStreamArray>();
    auto stream = makeSharedOutStream();
    items->push(ItemOutStreamArray::ElementType(decoder->itemAt(0), stream));
    if (decoder->extract(items) == false) {
        return false;
    }
    const auto content = stream->copyContent();
    return content.second == 8 && memcmp(content.first, "PLzmaSDK", 8) == 0;
}
#endif

int test_plzma_extract_emoji_password_uses_7zip_key(void) {
#if !defined(LIBPLZMA_NO_CRYPTO)
    PLZMA_TESTS_ASSERT(extracts_emoji_password_archive("p\xF0\x9F\x98\x80") == true)
    PLZMA_TESTS_ASSERT(extracts_emoji_password_archive(L"p\U0001F600") == true)
#endif
    return 0;
}

int test_plzma_extract_emoji_item_name_from_7z_encoder(void) {
    auto outStream = makeSharedOutStream();
    auto encoder = makeSharedEncoder(outStream, plzma_file_type_7z, plzma_method_LZMA2);
    encoder->add(makeSharedInStream("1", 1), Path(L"smile \xD83D\xDE0A.txt"));
    PLZMA_TESTS_ASSERT(encoder->open() == true)
    PLZMA_TESTS_ASSERT(encoder->compress() == true)
    const auto content = outStream->copyContent();
    auto decoder = makeSharedDecoder(makeSharedInStream(static_cast<const void *>(content.first), content.second), plzma_file_type_7z);
    PLZMA_TESTS_ASSERT(decoder->open() == true)
    PLZMA_TESTS_ASSERT(decoder->count() == 1)
    PLZMA_TESTS_ASSERT(strcmp(decoder->itemAt(0)->path().utf8(), "smile \xF0\x9F\x98\x8A.txt") == 0)
    return 0;
}

int main(int argc, char* argv[]) {
    int ret = 0;
    try {
        std::flush(std::cout) << plzma_version() << std::endl;
        
        if ( (ret = test_plzma_extract_test_settings()) ) {
            return ret;
        }
        
        if ( (ret = test_plzma_extract_lone_surrogate_names_to_separate_files()) ) {
            return ret;
        }
        
        if ( (ret = test_plzma_extract_emoji_password_uses_7zip_key()) ) {
            return ret;
        }
        
        if ( (ret = test_plzma_extract_emoji_item_name_from_7z_encoder()) ) {
            return ret;
        }
        
        if ( (ret = test_plzma_extract_broken_input_stream1()) ) {
            return ret;
        }
        
        if ( (ret = test_plzma_extract_broken_input_stream2()) ) {
            return ret;
        }
        
        if ( (ret = test_plzma_extract_test4()) ) {
            return ret;
        }
        
        if ( (ret = test_plzma_extract_test3()) ) {
            return ret;
        }
        
        if ( (ret = test_plzma_extract_test2()) ) {
            return ret;
        }
        
        if ( (ret = test_plzma_extract_test1()) ) {
            return ret;
        }
    } catch (const Exception & e) {
        std::flush(std::cout) << "PLZMA Exception [" << e.code() << "]:" << std::endl;
        if (e.what()) {
            std::flush(std::cout) << "what: " << e.what() << std::endl;
        }
        if (e.reason()) {
            std::flush(std::cout) << "reason: " << e.reason() << std::endl;
        }
        if (e.file()) {
            std::flush(std::cout) << "file: " << e.file() << std::endl;
        }
        std::flush(std::cout) << "line: " << e.line() << std::endl;
        throw;
    } catch (const std::exception & e) {
        std::flush(std::cout) << "std exception:" << std::endl;
        if (e.what()) {
            std::flush(std::cout) << "what: " << e.what() << std::endl;
        }
        throw;
    } catch (...) {
        std::flush(std::cout) << "unknown exception:" << std::endl;
        throw;
    }
    
//    while (1) {
//        usleep(50);
//    }
    
    return ret;
}

#include "../test_files/file__1_7z.h"
