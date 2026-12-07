#pragma once

#include <windows.h>
#include <windows.h>
#include <vector>

#pragma comment ( lib , "ntdll.lib" )

using i8 = signed char;
using i16 = short;
using i32 = int;
using i64 = long long;
using u8 = unsigned char;
using u16 = unsigned short;
using u32 = unsigned int;
using u64 = unsigned long long;
using f32 = float;
using f64 = double;
using uptr = unsigned long long;
using iptr = long long;
using usize = unsigned long long;

extern "C" i32 NTAPI NtQuerySystemInformation( u32 , void* , u32 , u32* );
extern "C" i32 NTAPI NtOpenProcess( HANDLE* , u32 , void* , void* );
extern "C" i32 NTAPI NtDuplicateObject( HANDLE , HANDLE , HANDLE , HANDLE* , u32 , u32 , u32 );
extern "C" i32 NTAPI NtQueryInformationProcess( HANDLE , u32 , void* , u32 , u32* );
extern "C" i32 NTAPI NtClose( HANDLE );

namespace handle
{
    HANDLE get_handle( u32 pid ) noexcept;
} // namespace handle
