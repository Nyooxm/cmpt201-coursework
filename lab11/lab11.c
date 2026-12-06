#include <openssl/err.h>
#include <openssl/evp.h>
#include <openssl/pem.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define RED "\e[9;31m"
#define GRN "\e[0;32m"
#define CRESET "\e[0m"

#define handle_error(msg)                                                                          \
  do {                                                                                             \
    perror(msg);                                                                                   \
    exit(EXIT_FAILURE);                                                                            \
  } while (0)

// Task 3 Answers:
// 1. Changing the message (Message 1, changed n to N for Non), caused message 1 to be crossed out
// and red with "Do Not Trust!" sign.
// 2. Changing the signature a little by doing signature[0] += 1 for example caused ALL the messages
// to turn to Do Not Trust! and crossed out.
// 3. Changing the public key, for example, i changed the first letter M to m, and upon building it
// said "Could not load public key.%". So, yes it does detect an error.

size_t read_all_bytes(const char *filename, void *buffer, size_t buffer_size) {
  FILE *file = fopen(filename, "rb");
  if (!file) {
    handle_error("Error opening file");
  }

  fseek(file, 0, SEEK_END);
  long file_size = ftell(file);
  fseek(file, 0, SEEK_SET);

  if (file_size > buffer_size) {
    handle_error("File size is too large");
  }

  if (fread(buffer, 1, file_size, file) != file_size) {
    handle_error("Error reading file");
  }

  fclose(file);
  return file_size;
}

void print_file(const char *filename, const char *color) {
  FILE *file = fopen(filename, "r");
  if (!file) {
    handle_error("Error opening file");
  }

  printf("%s", color);
  char line[256];
  while (fgets(line, sizeof(line), file)) {
    printf("%s", line);
  }
  fclose(file);
  printf(CRESET);
}

int verify(const char *message_path, const char *sign_path, EVP_PKEY *pubkey);

int main() {
  // File paths
  const char *message_files[] = {"message1.txt", "message2.txt", "message3.txt"};
  const char *signature_files[] = {"signature1.sig", "signature2.sig", "signature3.sig"};

  // TODO: Load the public key using PEM_read_PUBKEY
  FILE *fp = fopen("public_key.pem", "r");
  if (!fp) {
    handle_error("Error opening public key");
  }

  EVP_PKEY *pubkey = PEM_read_PUBKEY(fp, NULL, NULL, NULL);
  if (!pubkey) {
    fprintf(stderr, "Could not load public key.");
    exit(EXIT_FAILURE);
  }
  fclose(fp);

  // Verify each message
  for (int i = 0; i < 3; i++) {
    printf("... Verifying message %d ...\n", i + 1);
    int result = verify(message_files[i], signature_files[i], pubkey);

    if (result < 0) {
      printf("Unknown authenticity of message %d\n", i + 1);
      print_file(message_files[i], CRESET);
    } else if (result == 0) {
      printf("Do not trust message %d!\n", i + 1);
      print_file(message_files[i], RED);
    } else {
      printf("Message %d is authentic!\n", i + 1);
      print_file(message_files[i], GRN);
    }
  }

  EVP_PKEY_free(pubkey);

  return 0;
}

/*
    Verify that the file `message_path` matches the signature `sign_path`
    using `pubkey`.
    Returns:
         1: Message matches signature
         0: Signature did not verify successfully
        -1: Message is does not match signature
*/
int verify(const char *message_path, const char *sign_path, EVP_PKEY *pubkey) {
#define MAX_FILE_SIZE 512
  unsigned char message[MAX_FILE_SIZE];
  unsigned char signature[MAX_FILE_SIZE];

  // TODO: Check if the message is authentic using the signature.
  // Look at: https://wiki.openssl.org/index.php/EVP_Signing_and_Verifying
  // as per assignment: needs to call EVP_DigestVerifyInit(), EVP_DigestVerifyUpdate(),
  // EVP_DigestVerifyFinal()
  // read all data from message_path file into the message array
  size_t message_len = read_all_bytes(message_path, message, MAX_FILE_SIZE);

  // read all data from sign_path file into the signature array
  size_t signature_len = read_all_bytes(sign_path, signature, MAX_FILE_SIZE);

  // Changing signature for Task 3:
  //  signature[0] += 1;

  // allocate a new digest context using evp_md_ctx_new()
  EVP_MD_CTX *ctx = NULL;
  ctx = EVP_MD_CTX_new();
  if (ctx == NULL) {
    printf("EVP_MD_CTX_create failed, error 0x%lx\n", ERR_get_error());
    return -1;
  }

  // on the digest, initialize it, update it, and verify it (using "EVP_DigestVerify______()"
  int rc = EVP_DigestVerifyInit(ctx, NULL, EVP_sha256(), NULL, pubkey);
  if (rc != 1) {
    EVP_MD_CTX_free(ctx);
    return -1;
  }

  if (1 != EVP_DigestVerifyUpdate(ctx, message, message_len)) {
    EVP_MD_CTX_free(ctx);
    return -1;
  }

  int ret = EVP_DigestVerifyFinal(ctx, signature, signature_len);

  if (ret == 1) {
    return 1; // valid
  } else if (ret == 0) {
    return 0;
  }
  return -1;
}
