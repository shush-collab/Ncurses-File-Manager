#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/stat.h>
#include <string.h>
#include "../src/fm.h"

#define TEST_DIR      "./test/test_dir"
#define SRC_FILE      "./test/test_src.txt"
#define DST_FILE      "./test/test_dst.txt"

void setup(void) {
    mkdir("./test", 0755);
    mkdir(TEST_DIR, 0755);

    FILE *f = fopen(SRC_FILE, "w");
    ck_assert_ptr_nonnull(f);
    fputs("Hello, Test!", f);
    fclose(f);
}

void teardown(void) {
    unlink(SRC_FILE);
    unlink(DST_FILE);
    rmdir(TEST_DIR);
    rmdir("./test");
    free_entries();
}

START_TEST(test_is_directory_true){
    int res = is_directory(TEST_DIR);
    ck_assert_int_eq(res, 1);
}
END_TEST

START_TEST(test_is_directory_false){
    int res = is_directory(SRC_FILE);
    ck_assert_int_eq(res, 0);
}
END_TEST

START_TEST(test_copy_file_success){
    int res = copy_file(SRC_FILE, DST_FILE);
    ck_assert_int_eq(res, 0);

    FILE *f = fopen(DST_FILE, "r");
    ck_assert_ptr_nonnull(f);
    char buf[100];
    fgets(buf, sizeof(buf), f);
    fclose(f);
    ck_assert_str_eq(buf, "Hello, Test!");
}
END_TEST

START_TEST(test_move_file_success){
    char dst_path[256];
    snprintf(dst_path, sizeof(dst_path), "%s/new.txt", TEST_DIR);
    int res = move_file(SRC_FILE, dst_path);
    ck_assert_int_eq(res, 0);

    ck_assert_int_eq(access(SRC_FILE, F_OK), -1);
    ck_assert_int_eq(access(dst_path, F_OK), 0);

    unlink(dst_path);
}
END_TEST

START_TEST(test_delete_file){
    FILE *f = fopen(SRC_FILE, "w"); fclose(f);
    int res = delete_file(SRC_FILE);
    ck_assert_int_eq(res, 0);
    ck_assert_int_eq(access(SRC_FILE, F_OK), -1);

    f = fopen(SRC_FILE, "w"); fclose(f);
}
END_TEST

START_TEST(test_load_dir){
    int rc = load_dir("src");
    ck_assert_int_eq(rc, 0);
    ck_assert_int_gt(sizeOfDir, 0);
    ck_assert_str_eq(files[0].name, "..");
}
END_TEST

Suite *fm_suite(void) {
    Suite *s;
    TCase *tc_core;

    s = suite_create("FileManager");
    tc_core = tcase_create("Core");

    tcase_add_checked_fixture(tc_core, setup, teardown);
    tcase_add_test(tc_core, test_is_directory_true);
    tcase_add_test(tc_core, test_is_directory_false);
    tcase_add_test(tc_core, test_copy_file_success);
    tcase_add_test(tc_core, test_move_file_success);
    tcase_add_test(tc_core, test_delete_file);
    tcase_add_test(tc_core, test_load_dir);

    suite_add_tcase(s, tc_core);
    return s;
}

int main() {
    int number_failed;
    SRunner *sr = srunner_create(fm_suite());
    srunner_run_all(sr, CK_NORMAL);
    number_failed = srunner_ntests_failed(sr);
    srunner_free(sr);
    return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
