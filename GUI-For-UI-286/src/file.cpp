#include "file.h"

// Find a file on the disk
struct FATEntry* FindFile(char* name, struct FATEntry* fileSource) {

    // Pre-declare indices
    short match_b, match_e;
    char* src_base;
    char* src_extension;
    unsigned short e = 0, i = 0;
    for (i = 0; i < 12 && name[i] != 0; i++) if (name[i] >= 'a' && name[i] <= 'z') name[i] -= 0x20;

    // Find an entry that matches the pattern
    for (e = 0; e < MAX_ENTRIES && fileSource->name[0] != 0; e++, fileSource++) {

        // Set the base and extension pointers properly
        src_base = name;
        src_extension = name;
        while (*src_extension != '.' && *src_extension != 0) src_extension++;
        if (*src_extension == '.') src_extension++;

        // Check for matching extension
	match_e = 1;
        for (i = 0; i < 3 && match_e; i++) {
            if (src_extension[i] != fileSource->extension[i]) {
                if (src_extension[i] == 0 && fileSource->extension[i] == ' ') break;
                else match_e = 0;
            }
        }
        if (!match_e) continue;

        // Check for matching basename
	match_b = 1;
        for (i = 0; i < 8 && match_b; i++) {
            if (src_base[i] != fileSource->name[i]) {
                if ((src_base[i] == '.' || src_base[i] == 0) && fileSource->name[i] == ' ') break;
                else match_b = 0;
            }
        }
        if (!match_b) continue;

        // A matching file was found, return the pointer to it
        if (match_b && match_e) return fileSource;

    }

    // If it exits the loop normally, it could not find a matching file
    return 0;

}

// Open a file and place the contents in a memory address
short OpenFile(char* name, char __far* addr) {
	
    // Initialize variables and read the sector
    struct FATEntry* ent;
    unsigned long addr_int = (unsigned long) addr;
    char res = ReadSector(SPF+3, 0x7C00, (MAX_ENTRIES*0x40) / 512, 0);
    //if (res < 0) return -1;
               
    // Find the relating entry for the file; return -2 if failed to find one  
    ent = FindFile(name, (struct FATEntry*) mem(0x7C00));
    if (!ent) return -2;

    // Load entry
    res = ReadSector((ent->sector)+(SPF+3+ROOT_DIRS)*SPC - 2, (addr_int >> 12) + (addr_int & 0xFFFF), (ent->size >> 9), 0);
    //if (res == -1) return -1;

    // Return 0 if successful
    return 0;
}

// Create an empty file on the disk
short CreateFile(char* name, struct FATEntry* fileSource) {

    short res;
    struct FATEntry* fileEntry = fileSource; 
    unsigned short e = 0, i = 0, n = 0;

    // Capitalize all letters
    for (i = 0; i < 12 && name[i] != 0; i++) if (name[i] >= 'a' && name[i] <= 'z') name[i] -= 0x20;

    // Load disk sector containing the table of files
    res = ReadSector(SPF+3, ptr(fileEntry), (MAX_ENTRIES*0x40) / 512, 0);
    if (res < 0) return -1;

    // Find deleted or empty entry
    for (e = 0; e < MAX_ENTRIES && fileEntry->name[0] != 0; e++, fileEntry++) 
        if (fileEntry->name[0] == 0xE5 || fileEntry->name[0] == 0) break;

    // If maximum entries have been used, error
    if (e == MAX_ENTRIES) return -4;

    // Create new entry
    // Focus on lower 32 bytes first that contains the file information
    // Place file's base name
    for (n = 0, i = 0; n < 8 && name[n] != '.' && name[n] != 0 && name[n] != ' '; n++, i++) fileEntry->name[n] = name[n];
    while (i < 8) {
        fileEntry->name[i] = ' ';
        ++i;
    }

    // Place extension of the file
    ++n;
    if (name[n-1] == '.') for (e = 0; e < 3 &&  name[n+e] != 0; e++) fileEntry->extension[e] = name[n+e];
    else e = 0;
    while (e < 3) {
        fileEntry->extension[e] = ' ';
        ++e;
    }

    // Set the different attributes (0 will be used as a placeholder)
    fileEntry->attr = 0;
    for (e = 0; e < 10; e++) fileEntry->notUsed[e] = 0;
    fileEntry->rawTime = 0;
    fileEntry->rawDate = 0;
    fileEntry->sector = 0;
    fileEntry->size = 0;
    
    // Focus on upper 32 bytes for long file name support
    // Start character
    fileEntry->start = 'A';

    // Copy entire file's name into the long file name (split into 3 segments of 5, 6, and 2 characters)
    // Once completed, the rest are filled with 0's
    n = 1;
    for (e = 0; e < 13; e++) {

        if (name[e] == 0) n = 0; // Find end of string

        if (n) { // File's name is still printed
            if (e < 5) fileEntry->longName1[e] = (unsigned short) name[e];
            else if (e < 11) fileEntry->longName2[e-5] = (unsigned short) name[e];
            else fileEntry->longName3[e-11] = (unsigned short) name[e];
        } else { // File's name has already ended
            if (e < 5) fileEntry->longName1[e] = 0;
            else if (e < 11) fileEntry->longName2[e-5] = 0;
            else fileEntry->longName3[e-11] = 0;
        } 
        
    }

    // Set long file name entry attributes (checksum is calculated from the name bytes)
    fileEntry->longAttr = 0x0F;
    fileEntry->longType = 0;
    fileEntry->checksum = 0;
    for (e = 0; e < 11; e++) fileEntry->checksum += fileEntry->name[e];
    fileEntry->zero = 0;

    // Update table on disk
    res = WriteSector(SPF+3, ptr(fileSource), (MAX_ENTRIES*0x40) / 512, 0);
    if (res < 0) return -3;
    return 0;
}

// Delete a file from the disk
short DeleteFile(char* name, struct FATEntry* fileSource) {

    // Pre-declare entries
    short res;
    struct FATEntry* fileEntry; 

    // Load disk sector containing the table of files
    res = ReadSector(SPF+3, ptr(fileSource), (MAX_ENTRIES*0x40) / 512, 0);
    if (res < 0) return -1;

    // Locate file
    fileEntry = FindFile(name, fileSource);
    if (fileEntry == 0) return -2;

    // "Delete" entry by setting the first character of the name to 0xE5
    fileEntry->name[0] = 0xE5;

    // Update table on disk
    res = WriteSector(SPF+3, ptr(fileSource), (MAX_ENTRIES*0x40) / 512, 0);
    if (res < 0) return -3;
    return 0;
}
