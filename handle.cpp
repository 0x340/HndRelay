#include "handle.hpp"

namespace handle
{
    struct handle_entry
    {
        void* object;
        uptr owner_process;
        uptr handle_value;
        u32 access;
        u16 backtrace;
        u16 type;
        u32 attributes;
        u32 reserved;
    }; // struct handle_entry

    struct handle_info
    {
        uptr count;
        uptr reserved;
        handle_entry entries[ 1 ];
    }; // struct handle_info

    struct object_attributes
    {
        u32 length;
        u32 padding;
        void* root_directory;
        void* object_name;
        u32 attributes;
        u32 padding2;
        void* security_descriptor;
        void* security_quality_of_service;
    }; // struct object_attributes

    struct process_info
    {
        i32 exit_status;
        u32 padding1;
        void* peb;
        uptr affinity;
        i32 priority;
        u32 padding2;
        uptr process_id;
        uptr parent_id;
    }; // struct process_info

    HANDLE get_handle( u32 process_id ) noexcept
    {
        u32 size = 0x10000;
        std::vector<u8> buf( size );
        i32 status;
        //
        for ( ;; )
        {
            status = NtQuerySystemInformation( 64, buf.data( ), size, &size );
            //
            if ( status != ( i32 ) 0xC0000004 ) // if it fails then the buffer is to small
            {
                break;
            }
            //
            buf.resize( size ); // makes the buffer bigger for the next time
        }
        //
        if ( status < 0 )
        {
            return { nullptr };
        }
        //
        const u32 want = PROCESS_QUERY_INFORMATION | PROCESS_VM_READ | PROCESS_VM_WRITE | PROCESS_VM_OPERATION;
        handle_info* table = ( handle_info* ) buf.data( );
        //
        for ( uptr i = 0; i < table->count; ++i )
        {
            handle_entry& current = table->entries[ i ];
            //
            if ( current.owner_process == process_id || ( current.access & want ) != want )
            {
                continue;
            }
            //
            uptr client_id[ 2 ] = { current.owner_process, 0 };
            object_attributes attributes = { 0 };
            attributes.length = sizeof( object_attributes );
            //
            HANDLE holder = nullptr;
            NtOpenProcess( &holder, PROCESS_DUP_HANDLE, &attributes, client_id );
            //
            if ( !holder )
            {
                continue;
            }
            //
            HANDLE dup = nullptr;
            NtDuplicateObject( holder, ( HANDLE ) current.handle_value, ( HANDLE ) -1, &dup, want, 0, 0 ); // handle -1 is the psuedo handle of the current process
            NtClose( holder );
            //
            if ( !dup )
            {
                continue;
            }
            //
            process_info process = { 0 };
            NtQueryInformationProcess( dup, 0, &process, ( u32 ) sizeof( process ), nullptr ); // check if the handle is of the targets process
            //
            if ( ( u32 ) process.process_id == process_id )
            {
                return { dup };
            }
            //
            NtClose( dup );
        }
        //
        return { nullptr };
    }
} // namespace handle
