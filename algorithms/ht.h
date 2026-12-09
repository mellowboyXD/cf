// simple stb-style hash table implementation
// uses separate chaining for colision resolution
// author: mellowboyxd
//
// Notes:
// hash table can include a list of occupied indices
// length/contraint of index(after key has beeen hashed) is a property of the
// hash table and not a property of the hash function itself

#ifndef HT_H
#define HT_H

// API definitions

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// FNV_PRIMEx
#define FNV_PRIME32 ((1 << 24) + (1 << 8) + 0x93)
#define FNV_PRIME64 ((1 << 40) + (1 << 8) + 0xB3)
#define FNV_PRIME128 ((1 << 88) + (1 << 8) + 0x3B)
#define FNV_PRIME256 ((1 << 168) + (1 << 8) + 0x63)
#define FNV_PRIME512 ((1 << 344) + (1 << 8) + 0x57)
#define FNV_PRIME1024 ((1 << 680) + (1 << 8) + 0x8D)

typedef struct htable_conf ht_t; // forward declare type
typedef uint16_t hash_t; // hashed key type

/**
 * creates a hash table with default sensible initial capacity, load factor 
 * and hash function.
 * @param cap - initial capacity of the hash table. must be power of 2
 * @returns a pointer to newly allocated hash table. Caller must call ht_free to
 * destroy.
 */
ht_t *ht_create();

#define ht_insert(ht, key, value) \
	(ht_insert_func((ht), (key), (value), sizeof((value))))

/**
 * @param cap - initial capacity of the hash table. must be power of 2
 * @param load_factor - load factor (alpha) of the hash table. optimal values between 1 and 3
 * @param h - pointer to hash function that accepts a key and the size of the hash table
 * @returns a pointer to newly allocated hash table. Caller must call ht_free to
 * destroy
 */
ht_t *ht_create_func(unsigned cap, float load_factor,
		     hash_t (*h)(char const *key));

/**
 * destroys an existing hash table and set the pointer pointed to by ht to NULL.
 * @param ht - pointer to an existing hash table.
 */
void ht_free(ht_t **ht);

/**
 * @param ht - the existing hash table
 * @param key - the unhashed key
 * @param success - out pointer determining whether or not operation was a success
 * @returns a pointer to the value hashed at key
 */
void *ht_find(ht_t *ht, char const *key, bool *success);

/**
 * inserts key-value into the hash table
 * @param ht - the existing hash table
 * @param key - the unhashed key
 * @param value - value to be inserted into the hash table
 * @param nbytes - the size of value data to be inserted
 * @returns true on success, false otherwise
 */
bool ht_insert_func(ht_t *ht, char const *key, void *value, size_t nbytes);

/**
 * removes a key-value pair from the hash table
 * @param ht - the existing hash table
 * @param key - the unhashed key
 * @returns true on success, false otherwise.
 */
bool ht_delete(ht_t *ht, char const *key);

// TODO: delete line below: this was added for lsp support only
#define HT_IMPLEMENTATION

#ifdef HT_IMPLEMENTATION

// API Implementations

#include <assert.h>
#include <stdlib.h>

struct htable_conf {
	struct ht_llnode **buckets; // dynamic-array of pointers to head of list
	size_t size; // number of elements currently in hash table
	size_t cap; // max number of elements that can fit in hash table
	hash_t (*h)(char const *key); // pointer to hash function
	float load_factor; // optimal values between 1 and 3 [https://en.wikipedia.org/wiki/Hash_table]
};

// hashed key always points to the head of the linked list
struct ht_llnode {
	char const *key; // unhashed key
	void *value; // pointer to data being stored in hash table. *copies memory addresses*
	struct ht_llnode *next; // pointer to next node
};

#define fnv_prime(nbytes)                  \
	((nbytes) == 4	 ? FNV_PRIME32 :   \
	 (nbytes) == 8	 ? FNV_PRIME64 :   \
	 (nbytes) == 16	 ? FNV_PRIME128 :  \
	 (nbytes) == 32	 ? FNV_PRIME256 :  \
	 (nbytes) == 64	 ? FNV_PRIME512 :  \
	 (nbytes) == 128 ? FNV_PRIME1024 : \
			   0)

// A couple of hash function implementations

/**
 * Simple hash function that was implemented in my DSA Using C class.
 */
hash_t kf_hash(char const *key)
{
	hash_t hash = 0xF00D;
	size_t n = strlen(key);
	if (key && n > 0) {
		hash ^= (key[0] << 8);
		hash ^= key[n - 1];
	}

	return hash;
}

hash_t fnv0_hash(char const *key)
{
	assert(sizeof(hash_t) >= 4);

	hash_t hash = 0;
	hash_t prime = fnv_prime(sizeof(hash_t));
	for (unsigned char c = *key; c != '\0'; c++) {
	}
}

/**
 * I could have used malloc directly instead of creating this useless func. But
 * I just wanted to make myself happy by tricking myself into thinking that
 * somewhere in te future, which I highly doubt is going to happen, I will
 * replace this with my own arena allocator. The latter is something I've been
 * wanting to experiment with.
 *
 * This should be a general purpose heap allocator.
 *
 * @param nbytes - the number of bytes to allocate
 * @returns a pointer to the allocated memory. returns NULL if nbytes == 0 or
 * allocation failure.
 */
void *ht_alloc(size_t nbytes)
{
	if (nbytes == 0) {
		return NULL;
	}

	return malloc(nbytes);
}

/**
 * for good, there is also evil. general purpose deallocator. nemesis of ht_alloc
 * @param pmem - pointer to a pointer to previously allocated memory. the pointer
 * to the allocated memory is set to NULL.
 */
void ht_dealloc(void **pmem)
{
	if (pmem) {
		free(*pmem);
		*pmem = NULL;
	}
}

/**
 * copies nbytes from src to dest
 * @param src - source memory
 * @param dest - destination memory
 * @param nbytes - number of bytes to copy
 * @returns a pointer to dest on success.
 */
void *ht_memcpy(void *src, void *dest, size_t nbytes)
{
	return memcpy(dest, src, nbytes);
}

// strdup is non-standard, can u believe it?? in big ol' 2026???
// well its introduced in C23, but we're targetting C11. WHY???
/**
 * @param str- null-terminated byte string
 * @returns null-terminated byte string that must be deallocated. returns NULL 
 * on allocation failures.
 */
char *ht_strdup(char const *str)
{
	size_t n = strlen(str);
	char *dup = ht_alloc((n + 1) * sizeof(*dup));
	if (!dup) {
		return NULL;
	}

	for (int i = 0; i < n; i++) {
		dup[i] = str[i];
	}
	dup[n] = '\0';
	return dup;
}

/**
 * @param src - source string
 * @param dest - destination string
 * @returns true if src is lexicographically equal to dest.
 */
bool ht_streq(char const *src, char const *dest)
{
	return strcmp(src, dest) == 0;
}

/**
 * creates a new linked-list node and returns a pointer to it.
 * @param key - the unhashed key string
 * @param value - a pointer to value
 * @param nbytes - the size of the data pointed to by value
 * @param next - the next node in the list or null.
 */
struct ht_llnode *ht_node_create(char const *key, void *value, size_t nbytes,
				 struct ht_llnode *next)
{
	if (!key) {
		return NULL;
	}

	struct ht_llnode *node = ht_alloc(sizeof(*node));
	if (!node) {
		return NULL;
	}

	node->next = next;
	node->key = ht_strdup(key);
	if (!node->key) {
		ht_dealloc((void **)&node);
		return NULL;
	}

	if (nbytes == 0) {
		node->value = NULL;
		return node;
	}

	if (!value) {
		node->value = NULL;
	} else {
		node->value = ht_alloc(nbytes);
		if (!node->value) {
			ht_dealloc((void **)&node->key);
			ht_dealloc((void **)&node);
			return NULL;
		}

		if (!ht_memcpy(value, node->value, nbytes)) {
			ht_dealloc((void **)&node->key);
			ht_dealloc((void **)&node);
			return NULL;
		}
	}

	// success
	return node;
}

/**
 * destroys a linked-list node
 * @param pnode - pointer to a pointer to a previosly allocated node. pointer to
 * node is set to null.
 */
void ht_node_free(struct ht_llnode **pnode)
{
	if (!pnode || !*pnode) {
		return;
	}

	// there's a lot of pointers here man.
	ht_dealloc((void **)&(*pnode)->key);
	ht_dealloc((void **)&(*pnode)->value);
	ht_dealloc((void **)pnode);
}

bool ht_node_overwrite_value(struct ht_llnode *node, void *value, size_t nbytes)
{
	if (!node) {
		return false;
	}

	void *new = ht_alloc(nbytes);
	if (!new) {
		// failed allocation
		return false;
	}

	if (value && !ht_memcpy(value, new, nbytes)) {
		// failed copy or value is null
		ht_dealloc(&new);
		return false;
	}

	ht_dealloc(&node->value);
	if (!value) {
		// node->value should already be null
		ht_dealloc(&new);
		return true;
	}

	node->value = new;
	return true;
}

/**
 * @param num - a possibly power of 2 number
 * @returns true if the number is a power of 2, false otherwise. I think this
 * function is simple enough for it to be inlined.
 */
inline bool ht_is_power_of_2(unsigned num)
{
	// 0101 - 5
	// 0100 - 4
	// 0011 - 3
	return (num & (num - 1)) == 0;
}

bool ht_should_rehash(struct htable_conf *ht)
{
	if (!ht) {
		return false;
	}

	float lf = (float)ht->size / ht->cap;
	return lf == ht->load_factor;
}

ht_t *ht_create_func(unsigned cap, float load_factor,
		     hash_t (*h)(char const *key))
{
	if (cap == 0 || h == NULL || load_factor == 0) {
		return NULL;
	}

	if (!ht_is_power_of_2(cap)) {
		return NULL;
	}

	// will the compiler type-cast as expected?
	struct htable_conf *ht = ht_alloc(sizeof(*ht));
	if (!ht) {
		return NULL;
	}
	ht->size = 0;
	ht->cap = cap;
	ht->load_factor = load_factor;
	ht->h = h;

	ht->buckets = ht_alloc(cap * sizeof(*ht->buckets));
	if (!ht->buckets) {
		// for some reason i can't just pass &ht
		ht_dealloc((void **)&ht);
		return NULL;
	}

	// initialize bucket slots to null
	for (int i = 0; i < cap; i++) {
		ht->buckets[i] = NULL;
	}

	return ht;
}

void ht_free(ht_t **pht)
{
	if (!pht || !*pht) {
		return;
	}

	struct htable_conf *ht = *pht;

	// go into each slot and free all nodes
	for (size_t i = 0; i < ht->size; i++) {
		struct ht_llnode *curr = ht->buckets[i];
		while (curr) {
			struct ht_llnode *next = curr->next;
			ht_node_free(&curr);
			curr = next;
		}
		ht->buckets[i] = NULL;
	}
	ht_dealloc((void **)&ht->buckets);
	ht_dealloc((void **)pht);
}

void *ht_find(ht_t *ht, char const *key, bool *success)
{
	if (!ht || !key) {
		if (success) {
			*success = false;
		}
		return NULL;
	}

	hash_t hashed_key = ht->h(key);
	hash_t index = hashed_key % ht->cap;
	struct ht_llnode *slot = ht->buckets[index];
	do {
		if (ht_streq(slot->key, key)) {
			if (success) {
				*success = true;
			}
			return slot->value;
		}

		slot = slot->next;
	} while (slot);

	// not found
	if (success) {
		*success = false;
	}
	return NULL;
}

bool ht_insert_func(ht_t *ht, char const *key, void *value, size_t nbytes)
{
	if (!ht || !key || key[0] == '\0') {
		return false;
	}

	hash_t hashed_key = ht->h(key);
	hash_t index = hashed_key % ht->cap;

	struct ht_llnode *head = ht->buckets[index];
	struct ht_llnode *curr = head;
	while (curr) {
		if (ht_streq(curr->key, key)) {
			// existing key, overwrite value
			return ht_node_overwrite_value(curr, value, nbytes);
		}
		curr = curr->next;
	}

	struct ht_llnode *new = ht_node_create(key, value, nbytes, head);
	if (!new) {
		// failed to create new node
		return false;
	}

	// insert at the head
	ht->buckets[index] = new;
	ht->size++;

	if (ht_should_rehash(ht)) {
		// TODO: resize && rehash
	}

	return true;
}

bool ht_delete(ht_t *ht, char const *key)
{
	if (!ht || !key) {
		return false;
	}

	hash_t hashed_key = ht->h(key);
	hash_t index = hashed_key % ht->cap;

	struct ht_llnode *prev = NULL;
	struct ht_llnode *slot = ht->buckets[index];
	while (slot) {
		if (ht_streq(slot->key, key)) {
			break;
		}

		prev = slot;
		slot = slot->next;
	}

	if (slot) {
		ht_node_free(&slot);
	}

	if (prev) {
		prev->next = NULL;
	}

	ht->size--;
	return true;
}

#endif // HT_IMPLEMENTATION
#endif // HT_H
