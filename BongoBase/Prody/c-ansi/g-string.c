// c-ansi/g-string.c, version 1.93 (ANSI)
// (c) Atos-Euronext Belgium - 2001, 2002, 2003

#include <stdarg.h>
#include <errno.h>


#include "c-ansi/stderr.h"
#include "c-ansi/p-string.h"
#include "c-ansi/g-string.h"
#include "c-ansi/alloc.h"
#include "c-ansi/magic.h"

#include "c-ansi/diggy.h"
#include "c-ansi/testy-diggy.h"


// G_STRING
// ========


// Ensure presence of "physical" buffer 
// POST: stuff in copied state
// POST: stuff's "logical" value NOT changed
#define m_G_STRING_SET_INITIAL_BUFFER(/*G_STRING_STUFF*/stuff, /*int*/u_minimalInitialBufferSize) {\
  if (stuff->nhi_string == NULL) {\
    int em_initialBufferSize = u_minimalInitialBufferSize; \
    int em_pStringLength = m_PStringLength(stuff->cv_pString);\
    if (em_initialBufferSize < OPTIMAL_BUFFER_SIZE_4_P_STRING_COPY(em_pStringLength)) \
      em_initialBufferSize = OPTIMAL_BUFFER_SIZE_4_P_STRING_COPY(em_pStringLength);\
    m_MALLOC((stuff)->nhi_string, (stuff)->c_bufferSize = em_initialBufferSize)\
    stuff->c_copiedLength = CopyPString(stuff->nhi_string,(stuff)->c_bufferSize,\
      (stuff)->cv_pString);\
    m_TRACK_IF(stuff->c_copiedLength < 0) \
  } \
}

// PRE: stuff in copied state (implies "logical" value == "physical" value)
// POST: offset is adjusted (mn_offset >= 0)
#define m_G_STRING_ADJUST_COPY_OFFSET(/*G_STRING_STUFF*/stuff,mn_offset) {\
  if (mn_offset == -1 || mn_offset > (stuff)->c_copiedLength) {\
    mn_offset = (stuff)->c_copiedLength;\
  } \
}


// Public function : see .h
int GStringCopy(G_STRING_STUFF stuff, int n_offset, struct P_STRING pString) {
  m_DIGGY_BOLLARD()

  int requiredBufferSize = OPTIMAL_BUFFER_SIZE_4_P_STRING_COPY(m_PStringLength(pString));
  m_G_STRING_SET_INITIAL_BUFFER(stuff, requiredBufferSize)
  m_G_STRING_ADJUST_COPY_OFFSET(stuff,n_offset) 
  requiredBufferSize += n_offset;
  if (requiredBufferSize >= stuff->c_bufferSize) {
    m_REALLOC(stuff->nhi_string, stuff->c_bufferSize = requiredBufferSize)
  } 
  stuff->c_copiedLength = CopyPString(stuff->nhi_string + (n_offset),
    stuff->c_bufferSize - (n_offset),pString) + (n_offset);

  stuff->cv_pString = o_PString2(stuff->nhi_string,stuff->c_copiedLength);

  m_DIGGY_RETURN(stuff->c_copiedLength)
} // GStringCopy

// Public function : see .h
int GStringImport(G_STRING_STUFF stuff, struct P_STRING cf_pString) {
  m_DIGGY_BOLLARD()
  
  if (stuff->nhi_string == NULL) {
    stuff->cv_pString = cf_pString;
    m_DIGGY_RETURN(COMPLETED__OK)
  } // if
  int ret = GStringCopy(stuff,0,cf_pString);
  m_TRACK_IF(ret < 0) 
  m_DIGGY_RETURN(COMPLETED__BUT)
} // GStringImport

#define PRINTF_MINIMAL_INITIAL_G_STRING_BUFFER_SIZE 8

// Public function : see .h
int GStringPrintf(G_STRING_STUFF stuff,  int n_offset,  const char *p_format, ...) {
  m_DIGGY_BOLLARD()

  m_G_STRING_SET_INITIAL_BUFFER(stuff,PRINTF_MINIMAL_INITIAL_G_STRING_BUFFER_SIZE)
  m_G_STRING_ADJUST_COPY_OFFSET(stuff,n_offset)

  int ret = -1 ;
  int try = 1 ;
  for (; try == 1 || ret >= stuff->c_bufferSize - n_offset; try++) {
    m_ASSERT(try <= 2)
    if (try == 2) {
      m_REALLOC(stuff->nhi_string, stuff->c_bufferSize = ret + n_offset + 1)
    } // if
    { va_list arguments;
      va_start(arguments,p_format);
      ret = vsnprintf(stuff->nhi_string + n_offset,stuff->c_bufferSize - n_offset,
        p_format,arguments);
      va_end(arguments);
    } // arguments
    m_ASSERT(ret >= 0) // To bad for compiler versions prior to C99...
  } // for
  stuff->c_copiedLength = n_offset + ret;

  stuff->cv_pString = o_PString2(stuff->nhi_string,stuff->c_copiedLength);
  m_DIGGY_RETURN(stuff->c_copiedLength)
} // GStringPrintf


// Public function : see .h
int GStringConvert(G_STRING_STUFF stuff,  IS_CHAR_FUNCTION n_isNeutralCharFunction,
  TO_CHAR_FUNCTION toCharFunction) {
  m_DIGGY_BOLLARD()

  m_G_STRING_SET_INITIAL_BUFFER(stuff, 1)
  stuff->c_copiedLength = ConvertPString(&stuff->cv_pString,b_C_TERMINATED,
    n_isNeutralCharFunction,toCharFunction);
  m_TRACK_IF(stuff->c_copiedLength < 0) 
  m_ASSERT(stuff->c_copiedLength < stuff->c_bufferSize) 
  m_DIGGY_RETURN(stuff->c_copiedLength);
} // GStringConvert


// G_STRING_SET
// ============

// Public function : see .h
int GStringSetCreateInstance(g_G_STRING_SET_STUFF *azh_stuff,  int cardinality) {
  m_DIGGY_BOLLARD()
  m_CALLOC( *azh_stuff, cardinality,sizeof(struct G_STRING) )

  m_DIGGY_RETURN(RETURNED)
} // GStringSetCreateInstance 


// Passed:
// - notNamedObjectStuff:
// - cardinality: 
static int GStringSetDisengage(g_G_STRING_SET_STUFF notNamedObjectStuff,  int cardinality) {
  m_DIGGY_BOLLARD()
  int i = 0;

  for (; i < cardinality; i++, notNamedObjectStuff++) {
    if (notNamedObjectStuff->nhi_string != NULL) {
      free(notNamedObjectStuff->nhi_string) ;
      notNamedObjectStuff->nhi_string = NULL;
    } // if
  } // for

  m_DIGGY_RETURN(RETURNED)
} // GStringSetDisengage


// Public function : see .h
int GStringSetDestroyInstance(g_G_STRING_SET_STUFF xh_notNamedObjectStuff,  int cardinality) {
  m_DIGGY_BOLLARD()

  m_TRACK_IF(GStringSetDisengage(xh_notNamedObjectStuff,cardinality) != RETURNED)
  free(xh_notNamedObjectStuff) ;

  m_DIGGY_RETURN(RETURNED)
} // GStringSetDestroyInstance


// G_STRINGS
// =========


struct GS_KEY_SETTINGS {
  int gStringSetElement;
  int gsKeysComparison;
  union {
    // Only significant with P_STRING__GS_KEYS_COMPARISON:
    struct {
      IS_CHAR_FUNCTION cn_isNeutralCharFunction;
      TO_CHAR_FUNCTION cn_toCharFunction;
    } pStringComparison ;
    // Only significant with INTRINSIC_VALUE__GS_KEYS_COMPARISON:
    struct {
      P_STRING_INTRINSIC_VALUE_FUNCTION pStringIntrinsicValueFunction;
      void *pr_pStringIntrinsicValueFunctionHandle;
    } intrinsicValueComparison ;
  } select ; 
};


struct INDEX_PROPERTIES {
  int gKeyCount;
  struct GS_KEY_SETTINGS *hs_gsKeySettings;
};


struct G_STRINGS {
  GREEN_COLLECTION_HANDLE h_greenCollectionHandle;
  int gStringSetCardinality;
  int n_gStringConveyance; 
  const int *cps_gStringConveyances; // not significant if general conveyance is specified
  NAMED_OBJECT_DESTROY_INSTANCE_FUNCTION c_namedObjectDestroyInstanceFunction;
  int indexesNumber;
  struct INDEX_PROPERTIES *vnhs_indexesProperties;
  m_DECLARE_MAGIC_FIELD(G_STRINGS_HANDLE)
};


// #see GREEN_ITEM_HANDLER__DISENGAGE_FUNCTION@c-ansi/green.h <gString>
static int GStringsDisengage(void *r_handle,  char *r_greenItemStuff) {
  G_STRINGS_HANDLE handle = (G_STRINGS_HANDLE) r_handle;
  m_CHECK_MAGIC_FIELD(G_STRINGS_HANDLE,handle)
  g_G_STRING_SET_STUFF gStringSetStuff = (g_G_STRING_SET_STUFF) r_greenItemStuff;
  
  int i = 0;
  for (; i < handle->gStringSetCardinality ; i++) {
    if ((handle->n_gStringConveyance >= 0? handle->n_gStringConveyance:
      (handle->cps_gStringConveyances)[i]) == NAMED_OBJECT__G_STRING_CONVEYANCE &&
      gStringSetStuff->acolyt.cnhr_handle != NULL) {
      m_TRACK_IF(handle->c_namedObjectDestroyInstanceFunction(gStringSetStuff[i].acolyt.cnhr_handle)
      != RETURNED)
    } // if
  } // for 
  m_TRACK_IF(GStringSetDisengage(gStringSetStuff, handle->gStringSetCardinality) != RETURNED)

  return RETURNED;
} // GStringsDisengage


// Passed:
// - m_bareGsKey:
// - m_gsKeysComparison:
// - ap_gsKey:
#define m_BARE_GS_KEY__GS_KEY(/*union BARE_GS_KEY*/ m_bareGsKey,\
  /*int*/ m_gsKeysComparison,  /*const struct GS_KEY* */ ap_gsKey) {\
  m_ASSERT((ap_gsKey)->gsKeysComparison == m_gsKeysComparison)\
  m_bareGsKey = ap_gsKey->bare;\
} 

// Passed:
// - m_bareGsKey:
// - m_gsKeysComparison:
// - p_gStringStuff:
// - c_pStringIntrinsicValueFunction:
// - cpr_pStringIntrinsicValueFunctionHandle:
#define m_BARE_GS_KEY__G_STRING(/*union BARE_GS_KEY*/m_bareGsKey, /*int*/gsKeysComparison,\
  /*G_STRING_STUFF*/ p_gStringStuff,\
  /*P_STRING_INTRINSIC_VALUE_FUNCTION*/c_pStringIntrinsicValueFunction,\
  /*void* */cpr_pStringIntrinsicValueFunctionHandle) {\
  switch (gsKeysComparison) {\
  case P_STRING__GS_KEYS_COMPARISON: \
    (m_bareGsKey).cp_pString = (p_gStringStuff)->cv_pString;\
  break; case INTRINSIC_VALUE__GS_KEYS_COMPARISON:\
    (m_bareGsKey).cen_intrinsicValue = (c_pStringIntrinsicValueFunction)\
      (cpr_pStringIntrinsicValueFunctionHandle,&(p_gStringStuff)->cv_pString);\
  break; case ACOLYT_VALUE__GS_KEYS_COMPARISON:\
    (m_bareGsKey).cen_acolytValue = (p_gStringStuff)->acolyt.cen_value;\
  break; case ACOLYT_HANDLE__GS_KEYS_COMPARISON:\
    (m_bareGsKey).cnr_acolytHandle = (p_gStringStuff)->acolyt.cnhr_handle;\
  break; default:\
    m_RAISE(ANOMALY__VALUE__D,gsKeysComparison)\
  }\
}


// #SEE GREEN_HANDLER__COMPARE_FUNCTION @ c-ansi/green.h
static int GStringsCompare(void *cpr_handle,  char b_frozen, int indexLabel,  int gKeyRank,
  char *pr_aGreenItemStuff,  char *npr_bGreenItemStuff,  union GENERIC_PARAMETER cr_bGKeys) {
  m_DIGGY_BOLLARD()
  G_STRINGS_HANDLE p_handle = (G_STRINGS_HANDLE) cpr_handle;
  m_CHECK_MAGIC_FIELD(G_STRINGS_HANDLE,p_handle)
  m_ASSERT(indexLabel < p_handle->indexesNumber)
m_DIGGY_INFO("indexLabel=%d gKeyRank=%d",indexLabel,gKeyRank)
  // Key settings:
  struct GS_KEY_SETTINGS *ap_gsKeySettings = (struct GS_KEY_SETTINGS *)UNDEFINED;
  { struct INDEX_PROPERTIES *ap_indexProperties = p_handle->vnhs_indexesProperties + indexLabel;

    m_ASSERT(gKeyRank < ap_indexProperties->gKeyCount)
    ap_gsKeySettings = ap_indexProperties->hs_gsKeySettings + gKeyRank;
  } // struct INDEX_PROPERTIES

  // Bare key 'a':
  union BARE_GS_KEY aBareGsKey ;
  { G_STRING_STUFF p_aGStringStuff = (G_STRING_STUFF) pr_aGreenItemStuff +
      ap_gsKeySettings->gStringSetElement;
    m_BARE_GS_KEY__G_STRING(aBareGsKey,  ap_gsKeySettings->gsKeysComparison, p_aGStringStuff,
      ap_gsKeySettings->select.intrinsicValueComparison.pStringIntrinsicValueFunction,
      ap_gsKeySettings->select.intrinsicValueComparison.pr_pStringIntrinsicValueFunctionHandle);
  } // G_STRING_STUFF

  // Bare key 'b':
  union BARE_GS_KEY bBareGsKey ;
  if (npr_bGreenItemStuff != NULL) {
    G_STRING_STUFF p_bGStringStuff = (G_STRING_STUFF) npr_bGreenItemStuff + 
      ap_gsKeySettings->gStringSetElement;
    m_BARE_GS_KEY__G_STRING(bBareGsKey,  ap_gsKeySettings->gsKeysComparison, p_bGStringStuff,
      ap_gsKeySettings->select.intrinsicValueComparison.pStringIntrinsicValueFunction,
      ap_gsKeySettings->select.intrinsicValueComparison.pr_pStringIntrinsicValueFunctionHandle);
  } else {
    const struct GS_KEY *ap_bGsKey = ((const struct GS_KEY *)cr_bGKeys.cr_pointer) + gKeyRank;
m_DIGGY_VAR_P(ap_bGsKey)
m_DIGGY_VAR_D((ap_bGsKey)->gsKeysComparison) m_DIGGY_VAR_D(ap_gsKeySettings->gsKeysComparison)
    m_BARE_GS_KEY__GS_KEY(bBareGsKey,  ap_gsKeySettings->gsKeysComparison,  ap_bGsKey)
  } // if
  
  // Compare bare keys:
  int comparison = UNDEFINED;
m_DIGGY_INFO("ap_gsKeySettings->gsKeysComparison=%d",ap_gsKeySettings->gsKeysComparison)
  switch (ap_gsKeySettings->gsKeysComparison) {
  case P_STRING__GS_KEYS_COMPARISON:
m_DIGGY_VAR_P_STRING(aBareGsKey.cp_pString)
m_DIGGY_VAR_P_STRING(bBareGsKey.cp_pString)
m_DIGGY_INFO("aBareGsKey.cp_pString.string=%p  bBareGsKey.cp_pString.string=%p,",aBareGsKey.cp_pString.string,  bBareGsKey.cp_pString.string)
    comparison = ComparePStrings(aBareGsKey.cp_pString,  bBareGsKey.cp_pString,
      ap_gsKeySettings->select.pStringComparison.cn_isNeutralCharFunction,
      ap_gsKeySettings->select.pStringComparison.cn_toCharFunction,!b_SUB_STRING_2); 
  break; case INTRINSIC_VALUE__GS_KEYS_COMPARISON:
    comparison = GET_COMPARISON(aBareGsKey.cen_intrinsicValue,bBareGsKey.cen_intrinsicValue);
  break; case ACOLYT_VALUE__GS_KEYS_COMPARISON:
    comparison = GET_COMPARISON(aBareGsKey.cen_acolytValue,bBareGsKey.cen_acolytValue);
  break; case ACOLYT_HANDLE__GS_KEYS_COMPARISON:
    comparison = GET_COMPARISON(aBareGsKey.cnr_acolytHandle,bBareGsKey.cnr_acolytHandle);
  break; default:
    m_RAISE(ANOMALY__VALUE__D,ap_gsKeySettings->gsKeysComparison)
  } // switch
  
m_DIGGY_VAR_COMPARISON(comparison)
  m_DIGGY_RETURN(comparison)
} // GStringsCompare


// Public function : see .h
int GStringsCreateInstance(G_STRINGS_HANDLE* azh_handle,  int expectedItemCount,
  int gStringSetCardinality, int n_gStringConveyance, const int *cnfps_gStringConveyances,
  NAMED_OBJECT_DESTROY_INSTANCE_FUNCTION c_namedObjectDestroyInstanceFunction) {
  m_DIGGY_BOLLARD()
  m_MALLOC_INSTANCE(*azh_handle)
  G_STRINGS_HANDLE handle = *azh_handle;

  handle->gStringSetCardinality = gStringSetCardinality;
  if (n_gStringConveyance == -1 && cnfps_gStringConveyances == NULL) n_gStringConveyance =
    VALUED_STRING__G_STRING_CONVEYANCE ;
  handle->n_gStringConveyance = n_gStringConveyance; 
  handle->cps_gStringConveyances = cnfps_gStringConveyances; 
  handle->c_namedObjectDestroyInstanceFunction = c_namedObjectDestroyInstanceFunction;
 
  handle->indexesNumber = 0;
  handle->vnhs_indexesProperties = NULL;

  m_TRACK_IF(GreenCollectionCreateInstance(&handle->h_greenCollectionHandle,  expectedItemCount,
    sizeof(struct G_STRING) * gStringSetCardinality,  GStringsDisengage,  GStringsCompare, NULL,
    sizeof(struct GS_KEY),handle) != RETURNED)

  m_ASSIGN_MAGIC_FIELD(G_STRINGS_HANDLE,handle)

  m_DIGGY_RETURN(RETURNED)
} // GStringsCreateInstance


// Public function : see .h
int GStringsFetch(G_STRINGS_HANDLE cp_handle,  int n_entry,
      g_G_STRING_SET_STUFF* acnt_gStringSetStuff) {
  m_DIGGY_BOLLARD()
  int entry = GreenCollectionFetch(cp_handle->h_greenCollectionHandle,n_entry,
    (char **)acnt_gStringSetStuff) ;
  m_TRACK_IF(entry < 0)
  m_DIGGY_RETURN(entry)
} // GStringsFetch


// Public function : see .h
int GStringsGetCount(G_STRINGS_HANDLE cp_handle,
      g_G_STRING_SET_STUFF *navnt_gStringSetStuff) {
  m_DIGGY_BOLLARD()
  int count = GreenCollectionGetCount(cp_handle->h_greenCollectionHandle,
    (char **)navnt_gStringSetStuff) ;
  m_TRACK_IF(count < 0)
  m_DIGGY_RETURN(count)
} // GStringsGetCount


// Public function : see .h
int GStringsAddIndex(G_STRINGS_HANDLE handle, int gKeyCount,
  int *na_indexSequenceBufferSize, int key1GStringSetElement, int key1GsKeysComparison,
  IS_CHAR_FUNCTION cn_gKey1IsNeutralCharFunction, TO_CHAR_FUNCTION cn_gKey1ToCharFunction,
  P_STRING_INTRINSIC_VALUE_FUNCTION c_gKey1PStringIntrinsicValueFunction,
  void *cfpr_gKey1PStringIntrinsicValueFunctionHandle, ...) {
  m_DIGGY_BOLLARD()

  m_REALLOC_ARRAY(handle->vnhs_indexesProperties,++(handle->indexesNumber))

  struct INDEX_PROPERTIES *a_indexProperties =
    handle->vnhs_indexesProperties + handle->indexesNumber-1 ;

  m_MALLOC_ARRAY(a_indexProperties->hs_gsKeySettings,a_indexProperties->gKeyCount = gKeyCount)

  va_list ap ;
  va_start(ap,cfpr_gKey1PStringIntrinsicValueFunctionHandle) ;

  int i = 0;
  struct GS_KEY_SETTINGS *s_gsKeySettings = a_indexProperties->hs_gsKeySettings;
  for ( ; i < gKeyCount ; i++, s_gsKeySettings++) {
m_DIGGY_INFO("i=%d, gKeyCount=%d",i,gKeyCount)
    if (i > 0) { 
      key1GStringSetElement = va_arg(ap,int);
      key1GsKeysComparison = va_arg(ap,int);
      cn_gKey1IsNeutralCharFunction = va_arg(ap,IS_CHAR_FUNCTION);
      cn_gKey1ToCharFunction = va_arg(ap,TO_CHAR_FUNCTION);
      c_gKey1PStringIntrinsicValueFunction = va_arg(ap,P_STRING_INTRINSIC_VALUE_FUNCTION);
      cfpr_gKey1PStringIntrinsicValueFunctionHandle = va_arg(ap,void *);
      
    } // if
    m_ASSERT(key1GStringSetElement < handle->gStringSetCardinality)
    s_gsKeySettings->gStringSetElement = key1GStringSetElement;
    int gStringConveyance = (handle->n_gStringConveyance >= 0? handle->n_gStringConveyance:
      handle->cps_gStringConveyances[key1GStringSetElement]);
    switch (s_gsKeySettings->gsKeysComparison = key1GsKeysComparison) {
    case P_STRING__GS_KEYS_COMPARISON:
      s_gsKeySettings->select.pStringComparison.cn_isNeutralCharFunction =
        cn_gKey1IsNeutralCharFunction;
      s_gsKeySettings->select.pStringComparison.cn_toCharFunction = cn_gKey1ToCharFunction;
    break; case INTRINSIC_VALUE__GS_KEYS_COMPARISON:
      s_gsKeySettings->select.intrinsicValueComparison.pStringIntrinsicValueFunction =
        c_gKey1PStringIntrinsicValueFunction;
      s_gsKeySettings->select.intrinsicValueComparison.pr_pStringIntrinsicValueFunctionHandle =
        cfpr_gKey1PStringIntrinsicValueFunctionHandle;
    break; case ACOLYT_VALUE__GS_KEYS_COMPARISON:
      m_ASSERT(gStringConveyance == VALUED_STRING__G_STRING_CONVEYANCE)
    break; case ACOLYT_HANDLE__GS_KEYS_COMPARISON:
      m_ASSERT(gStringConveyance == NAMED_OBJECT__G_STRING_CONVEYANCE)
    break; default:
      m_RAISE(ANOMALY__VALUE__D,key1GsKeysComparison)
    } // switch
  } // for
  va_end(ap) ;

  int indexLabel =
  GreenCollectionAddIndex(handle->h_greenCollectionHandle, gKeyCount, na_indexSequenceBufferSize);
  m_TRACK_IF(indexLabel < 0) ;

  m_DIGGY_RETURN(indexLabel)
} // GStringsAddIndex


// Public function : see .h
int GStringsIndexRequestRNew(G_STRINGS_HANDLE cp_handle, char* nf_indexRequestAutomaticBuffer) {
  m_DIGGY_BOLLARD()
  m_TRACK_IF(GreenCollectionIndexRequestRNew(cp_handle->h_greenCollectionHandle,
    nf_indexRequestAutomaticBuffer) != RETURNED)
  m_DIGGY_RETURN(RETURNED)
} // GStringsIndexRequestRNew
  
// Public function : see .h
int GStringsIndexRequestRAddCriterion(G_STRINGS_HANDLE cp_handle,
  char* nf_indexRequestAutomaticBuffer, struct G_REQUEST_CRITERION criterion,
  char b_lastCriterion) {
  m_DIGGY_BOLLARD()
m_DIGGY_VAR_D(b_lastCriterion)
  int completed = GreenCollectionIndexRequestRAddCriterion(cp_handle->h_greenCollectionHandle,
    nf_indexRequestAutomaticBuffer,criterion,b_lastCriterion); 
  m_TRACK_IF(completed < 0)
  m_DIGGY_RETURN(completed)
} // GStringsIndexRequestRAddCriterion


// Public function : see .h
int GStringsIndexRequest(G_STRINGS_HANDLE cp_handle,
  char* nf_indexRequestAutomaticBuffer, int criterionCount, int indexLabel1,
  unsigned int indexSeekFlags1, const struct GS_KEY *cps_gKeys1, ...) {
  m_DIGGY_BOLLARD()
  int completed = UNDEFINED;
  { va_list arguments;
    va_start(arguments,cps_gKeys1);
    m_TRACK_IF((completed = GreenCollectionIndexRequestV(cp_handle->h_greenCollectionHandle,
      nf_indexRequestAutomaticBuffer, criterionCount, indexLabel1, indexSeekFlags1,
      (union GENERIC_PARAMETER){ .cpr_pointer = cps_gKeys1}, arguments)) < 0)
    va_end(arguments) ;
  } // arguments
  m_DIGGY_RETURN(completed)
} // GStringsIndexRequest


// Public function : see .h
int GStringsIndexFetch(G_STRINGS_HANDLE cp_handle,
  char* nf_indexRequestAutomaticBuffer, unsigned int indexFetchFlags,
  g_G_STRING_SET_STUFF *acvnt_gStringSetStuff, int *nacvn_entry) {
  m_DIGGY_BOLLARD()

  int result = GreenCollectionIndexFetch(cp_handle->h_greenCollectionHandle,
    nf_indexRequestAutomaticBuffer, indexFetchFlags, (char **)acvnt_gStringSetStuff,nacvn_entry);
  m_TRACK_IF(result < 0)
  m_DIGGY_RETURN(result)
} // GStringsIndexFetch


// Public function : see .h
int GStringsVerifyIndexes(G_STRINGS_HANDLE handle) {
  m_DIGGY_BOLLARD()

  int completed = GreenCollectionVerifyIndexes(handle->h_greenCollectionHandle) ;
  m_TRACK_IF(completed < 0)
  
  m_DIGGY_RETURN(completed)
} // GStringsVerifyIndexes


// Public function : see .h
int GStringsPullOut(G_STRINGS_HANDLE handle,  G_STRINGS_ARRAY *at_gStringsArray) {
  m_DIGGY_BOLLARD()
  int count = GreenCollectionPullOut(handle->h_greenCollectionHandle, (char**)at_gStringsArray) ;
  m_ASSERT(count > 0)

  m_DIGGY_RETURN(count)
} // GStringsPullOut


// Public function : see .h
int GStringsFreeze(G_STRINGS_HANDLE handle, G_STRINGS_ARRAY **nap_gStringsArray) {
  m_DIGGY_BOLLARD()
  int count = GreenCollectionFreeze(handle->h_greenCollectionHandle, (char**)nap_gStringsArray);
  m_TRACK_IF(count <= 0)

  m_DIGGY_RETURN(count)
} // GStringsFreeze


// Public function : see .h
int GStringsClear(G_STRINGS_HANDLE handle, char b_fullClear) {
  m_DIGGY_BOLLARD()

  if (b_fullClear) {
    int count = GreenCollectionGetCount(handle->h_greenCollectionHandle,NULL);
    m_TRACK_IF(count < 0)
    
    int i = 0;
    for ( ; i < count ; i++) {
      G_STRING_STUFF n_gStringStuff = (G_STRING_STUFF)UNDEFINED;
      m_TRACK_IF(GreenCollectionFetch(handle->h_greenCollectionHandle,i, (char**)&n_gStringStuff) !=
        RETURNED)
      if (n_gStringStuff != NULL) {
        m_G_STRING_CLEAR(n_gStringStuff)   
      } // if
    } // for
  } // if
      
  m_TRACK_IF(GreenCollectionClear(handle->h_greenCollectionHandle) != RETURNED)

  m_DIGGY_RETURN(RETURNED)
} // GStringsClear

// Public function : see .h
int GStringsGetConveyance(G_STRINGS_HANDLE handle, int element) {
  m_DIGGY_BOLLARD()
  m_ASSERT(element < handle->gStringSetCardinality)
  if (handle->n_gStringConveyance >= 0) m_DIGGY_RETURN(handle->n_gStringConveyance)
  else m_DIGGY_RETURN(handle->cps_gStringConveyances[element])
} // GStringsGetConveyance 

// Public function : see .h
int GStringsDestroyInstance(G_STRINGS_HANDLE  xh_handle) {
  m_DIGGY_BOLLARD()
  if (xh_handle->indexesNumber > 0) {
    free(xh_handle->vnhs_indexesProperties);
  } // if

  int ret = GreenCollectionDestroyInstance(xh_handle->h_greenCollectionHandle) ;
  m_TRACK_IF(ret != RETURNED)

  m_DIGGY_RETURN(ret)
} // GStringsDestroyInstance
