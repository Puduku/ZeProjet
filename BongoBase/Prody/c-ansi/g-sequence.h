// c-ansi/g-sequence.h, version 1.93 (ANSI)
// (c) Atos-Euronext Belgium - 2001, 2002, 2003

// #SEE double-inclusion-4-generic-imaged-enums @ flint/images.h <__C_ANSI_G_SEQUENCE_H_INCLUDED__>
#ifndef __C_ANSI_G_SEQUENCE_H_INCLUDED__
#define __C_ANSI_G_SEQUENCE_H_INCLUDED__ 0
#endif

#if __C_ANSI_G_SEQUENCE_H_INCLUDED__ == 0 || __C_ANSI_G_SEQUENCE_H_INCLUDED__ == 2 
#if __C_ANSI_G_SEQUENCE_H_INCLUDED__ == 0

#include "flint/flags.h"
#include "c-ansi/stderr.h"
#include "c-ansi/alloc.h"
#include "c-ansi/c-stack.h"
#include "c-ansi/g-index.h"

#include <string.h>
#include <stdarg.h>

#include "c-ansi/diggy.h"
#include "c-ansi/testy-diggy.h"



// G-Request criteria:
// ------------------

#define CRITERIA_OP_FLAG__CLOSE1      0x001 // Close one bracket before op.
#define CRITERIA_OP_FLAG__CLOSE2      0x002 // Close two brackets before op.
#define CRITERIA_OP_FLAG__CLOSE3      0x004 // Close three brackets before op.
#define CRITERIA_OP_FLAG__AND         0x010 // And op.
#define CRITERIA_OP_FLAG__OR          0x020 // Or op.
#define CRITERIA_OP_FLAG__OPEN1       0x100 // Open one bracket after op. 
#define CRITERIA_OP_FLAG__OPEN2       0x200 // Open two brackets after op. 
#define CRITERIA_OP_FLAG__OPEN3       0x400 // Open three brackets after op. 

// Passed:
// - criteriaOpFlags
static inline int om_CriteriaOpFlagsOpenBracketCount(int me) {
  if (b_FLAGS_ON(me,CRITERIA_OP_FLAG__OPEN3)) return 3;
  else if (b_FLAGS_ON(me,CRITERIA_OP_FLAG__OPEN2)) return 2;
  else if (b_FLAGS_ON(me,CRITERIA_OP_FLAG__OPEN1)) return 1;
  return 0;
} // om_CriteriaOpFlagsOpenBracketCount 

// Passed:
// - criteriaOpFlags
static inline int om_CriteriaOpFlagsCloseBracketCount(int me) {
  if (b_FLAGS_ON(me,CRITERIA_OP_FLAG__CLOSE3)) return 3;
  else if (b_FLAGS_ON(me,CRITERIA_OP_FLAG__CLOSE2)) return 2;
  else if (b_FLAGS_ON(me,CRITERIA_OP_FLAG__CLOSE1)) return 1;
  return 0;
} // om_CriteriaOpFlagsCloseBracketCount 

// * Truly index-based seek flags:
// NOT key-based seek flag: mutually exclusive with other truly index-based seek flags: 
#define INDEX_SEEK_FLAG__ANY     0x01
// Key-based seek flags: 
#define INDEX_SEEK_FLAG__EQUAL   0x02
#define INDEX_SEEK_FLAG__LESS    0x04
#define INDEX_SEEK_FLAG__GREATER 0x08 
// * NON-index based seek flag: mutually exclusive with truly index-based seek flags: 
#define INDEX_SEEK_FLAG__LIKE    0x10 

#endif // __C_ANSI_G_SEQUENCE_H_INCLUDED__ == 0

#undef __FLINT_IMAGES_H_INCLUDED__
#define __FLINT_IMAGES_H_INCLUDED__ __C_ANSI_G_SEQUENCE_H_INCLUDED__
#include "flint/images.h"

// #REF enum-INDEX_SEEK
m_DEFINE_ENUM_ALIAS_BEGIN(m_IndexSeekFlagsImage)
  // seek in collection regarding index
  m_ENUM_ALIAS_VAL(INDEX_SEEK_FLAGS__ANY           ,INDEX_SEEK_FLAG__ANY)
  m_ENUM_ALIAS_VAL(INDEX_SEEK_FLAGS__EQUAL         ,INDEX_SEEK_FLAG__EQUAL)
  m_ENUM_ALIAS_VAL(INDEX_SEEK_FLAGS__LESS          ,INDEX_SEEK_FLAG__LESS)
  m_ENUM_ALIAS_VAL(INDEX_SEEK_FLAGS__LESS_EQUAL    ,INDEX_SEEK_FLAG__EQUAL | INDEX_SEEK_FLAG__LESS)
  m_ENUM_ALIAS_VAL(INDEX_SEEK_FLAGS__GREATER       ,INDEX_SEEK_FLAG__GREATER)
  m_ENUM_ALIAS_VAL(INDEX_SEEK_FLAGS__GREATER_EQUAL ,INDEX_SEEK_FLAG__EQUAL | INDEX_SEEK_FLAG__GREATER)
  m_ENUM_ALIAS_VAL(INDEX_SEEK_FLAGS__NOT_EQUAL     ,INDEX_SEEK_FLAG__LESS | INDEX_SEEK_FLAG__GREATER)
  m_ENUM_ALIAS_VAL(INDEX_SEEK_FLAGS__LIKE          ,INDEX_SEEK_FLAG__LIKE)
m_DEFINE_ENUM_ALIAS_END()

#if __C_ANSI_G_SEQUENCE_H_INCLUDED__ == 0

// #REF G_KEYS_LIFESPAN In order not to have handling lifespan of g-keys structure pointed
// by non-plain g-keys (that is, when the g-key value is a pointer rather than a integer (or float)
// value, the module support automatic copy of g-keys structure in dedicated "sequence buffer"

// May or may be NOT index-based selection:
struct G_REQUEST_CRITERION {
  int indexLabel;
  unsigned int indexSeekFlags;
  union g_G_KEYS cfr_gKeys; // Only significant with Key-based seek flag(s) #SEE G_KEYS_LIFESPAN
  unsigned int criteriaOpFlags;
} ;

// #REF om_GRequestCriterion <keys>
// Establish request criterion
//
// Passed:
// - indexLabel:
// - indexSeekFlags:
// - cfr_gKeys: only significant with Key-based seek flag(s) #SEE G_KEYS_LIFESPAN
// - criteriaOpFlags:
//
// Returned:
// - request criterion
static inline struct G_REQUEST_CRITERION om_GRequestCriterion(int indexLabel,
  unsigned int indexSeekFlags, union g_G_KEYS cfr_gKeys, unsigned int criteriaOpFlags) {
  struct G_REQUEST_CRITERION me = { .indexLabel = indexLabel,
    .indexSeekFlags = indexSeekFlags, .cfr_gKeys = cfr_gKeys, .criteriaOpFlags = criteriaOpFlags };
  return me;
} // om_GRequestCriterion


// Index sequence:
// ---------------

// Init new index sequence ("disabled" state - disambiguation purpose...)
// 
// Passed:
// - z_me:
//
// Changed:
// - *z_me:
// 
// Ret:
// - RETURNED: Ok
int o_IndexSequenceInit(char *z_me) ;

// Passed:
// - criterionCountMax:
// - n_gKeySize:
//   +  -1 special value: plain keys (not pointer) 
//   +  >0: size of key data 
// - gKeyCountMax: max number of keys for an index
// 
// Ret: index sequence buffer size
int o_IndexSequenceSize(int criterionCountMax, int n_gKeySize, int gKeyCountMax);   


// Add criterion to index sequence. When last criterion, the function ensures the flags are set
// properly:
// - first criterion:
//   + no flag set if unique criterion
//   + AND (<other criteria>) otherwise
// - other criteria:
//   + AND op. always wrapped by brackets to ensure precedence over OR op.
//   + last criterion terninated properly with closing brackets
//
// Passed:
// - me: state before (potential) criteria rectification...
// - criterionCountMax: MAX number of criteria (>= 1)
// - n_gKeySize:
//   +  -1 special value: plain keys (not pointer) 
//   +  >0: size of key data 
// - gKeyCountMax: max number of keys for an index
// - criterion: criterion to add
// - b_lastCriterion: last criterion ? (true / false)
//
// Changed:
// - *s_me: new criterion added; set of criteria possibly rectifed
//
// Ret:
// - COMPLETED__OK:
// - COMPLETED__BUT: (only possible when last criterion) rectification was necessary
int IndexSequenceAddCriterion(char *me, int criterionCountMax, int n_gKeySize, int gKeyCountMax,
  struct G_REQUEST_CRITERION criterion, char b_lastCriterion) ;

// G-indexes "extensions"
// ----------------------

#define b_ASCENDING b_FALSE0
#define b_DESCENDING b_TRUE

// (re-)set index iterator sequence according to the 1st criterion of the sequence 
//
// Passed:
// - handle: 
// - indexSequence: sequence with "rectified" criteria  
// - b_descending: indicating "direction" of "soft reset" 
//
// Changed:
// - *indexSequence: sequence is (re-)set ; call l_GIndexesSequenceNext() to
//   (re-)play the sequence. 
//
// Ret:
// - RETURNED: Ok
// - -1: anomaly is raised
int l_GIndexesSequenceReset(G_INDEXES_HANDLE handle, char *indexSequence, char b_descending);

// Update index iterator sequence: NEXT.
//
// Passed:
// - handle: 
// - indexSequence: sequence with "rectified" criteria; iterator sequence "current" 
// - b_descending:
//
// Changed:
// - indexSequence : iterator sequence "next"
// - *an_entry: item entry to retrieve : 
//   + -1 special value : not found, that is "disabled" or "no more"
//   + >= 0: corresponding entry
//
// Ret:
// - RETURNED: Ok
// - -1: anomaly is raised
int l_GIndexesSequenceNext(G_INDEXES_HANDLE handle, char *indexSequence, char b_descending,
  int *an_entry);


// Get current entry in index sequence.
//
// Passed:
// - handle:
// - p_indexSequence: sequence with "rectified" criteria; iterator sequence "current" 
//
// Changed:
// - *an_entry: 
//   + -1 special value : not found
//   + >= 0: corresponding entry
//
// Ret:
// - RETURNED: Ok
// - -1: anomaly is raised
int l_GIndexesSequenceCurrent(G_INDEXES_HANDLE handle,const char *p_indexSequence,
  int *an_entry);


#endif // __C_ANSI_G_SEQUENCE_H_INCLUDED__ == 0

// Manage double inclusion: update inclusion state:
#if __C_ANSI_G_SEQUENCE_H_INCLUDED__ == 0
#undef __C_ANSI_G_SEQUENCE_H_INCLUDED__
// Manage double inclusion: provoke 2nd inclusion:
#define __C_ANSI_G_SEQUENCE_H_INCLUDED__ 2
#include "c-ansi/g-sequence.h"
#else
#undef __C_ANSI_G_SEQUENCE_H_INCLUDED__
#define __C_ANSI_G_SEQUENCE_H_INCLUDED__ 3
#endif

#endif // __C_ANSI_G_SEQUENCE_H_INCLUDED__ == 0 || __C_ANSI_G_SEQUENCE_H_INCLUDED__ == 2

