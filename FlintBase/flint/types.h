// flint/types.h, version 1.93
// (c) Atos-Euronext Belgium - 2001, 2002, 2003
//
// Purpose: elementary definitions 
// =======

#ifndef __FLINT_TYPES_H_INCLUDED__
#define __FLINT_TYPES_H_INCLUDED__

#include "flint/ct-asserts.h"
#include "flint/images.h"
#include <stdlib.h>

// 1. Basic constants 
// ------------------

// Sentinel (integer) value for undefined variables
#define UNDEFINED 0xFADADE69

// Booleans

// Reminder: C's "technical" convention:
// Boolean value <----> Integer value 
// FALSE         <----> 0 
// TRUE          <----> != 0  

// The constant is named "FALSE0", just to emphase that 0 DOES represent "false"
// boolean value (hence, any kind of memory "zero-ization" de facto initializes boolean variables
// to "false")
#define b_FALSE0 0
#define b_TRUE  (!b_FALSE0)

// Check concordance between two boolean values.
//
// Passed:
// - b_venus:
// - b_mars:
//
// Ret: TRUE/FALSE
#define ob_HARMONY(b_venus,b_mars) (!!(b_venus) == !!(b_mars))

// 2. Generic parameters 
// --------------------- 

// We assume long long int may not be transported properly as generic integer: 
typedef long GENERIC_INTEGER ;
typedef unsigned long GENERIC_NATURAL ;

// Actually, since we use union GENERIC_PARAMETER, we don't that assert anymore:
m_CT_ASSERT(sizeof(GENERIC_INTEGER)==sizeof(void *))

// The simple, safe, ansi-c compatible, solution for handling generic arguments:
// (Our FIGHT: do all our best to remove AVOIDABLE castings in the code) 
union GENERIC_PARAMETER {
  // ONLY cases your are "allowed" to force casting to proper pointer "type" 
  void *cr_pointer;
  const void *cpr_pointer;
  // You are supposed NEVER force casting these data types:
  char *c_pointer;
  const char *cp_pointer;
  GENERIC_INTEGER c_integer;
  GENERIC_NATURAL c_natural;
  double c_real;
} ;

#define UNDEFINED_GENERIC_PARAMETER {.c_natural = UNDEFINED}
#define UNDEFINED_GENERIC_PARAMETER_ARGUMENT (union GENERIC_PARAMETER) UNDEFINED_GENERIC_PARAMETER



// 3. Safe casts
// -------------

// TODO: A virer!! mieux vaut utiliser une union const / non-const
// "Safe" assignation between pointers (seen as "data addresses") requiring a "cast" operation,
// due to type mismatch with 'const' qualifier. That is, this macro allows only assignation of a
// "read only" pointer into a "read and write" one, given the ONLY difference between the two
// pointers' type is the presence of 'const' qualifier for the "right" (assignee) pointer.
// If the assignation is not safe, an error (or warning, depending on compiler's settings) is raised
// at compile time...  
// 
// Passed:
// - m_lPtrType: left pointer's type (WITHOUT 'const' qualifier) 
// - p_rPtr: right (assignee, value) pointer to assign (pointed data is protected by 'const' qualifier)
//
// Created:
// - mep_lPtr: left (assigned, variable) pointer (REMOVED 'const' qualifier's protection of pointed data)
#define m_ASSIGN_LOCAL_EP_PTR__SAFE_CAST(m_lPtrType, mep_lPtr,  p_rPtr) \
m_CT_CHECK_VAL_TYPE(const m_lPtrType,p_rPtr); \
m_lPtrType mep_lPtr = (m_lPtrType) p_rPtr;


// TODO: #define EP_PTR__SAFE_CAST(m_epPtrType,  p_ptr)


// 4. Basic program exit statuses
// ------------------------------ 

m_DEFINE_TERNARY_ENUM(ExitStatusImage,
  SUCCESS__EXECUTIVE__EXIT_STATUS, = EXIT_SUCCESS,
  FAILURE__EXECUTIVE__EXIT_STATUS, = EXIT_FAILURE,
  NON_EXECUTIVE__EXIT_STATUS, = 100)
  // exit status in [0-99] means effective execution ; 0 always means "success"...
  // exit status 100 means exit WITHOUT execution  
  // (bad option(s) arguments(s), simple help request, etc.) 

#endif // __FLINT_TYPES_H_INCLUDED__

