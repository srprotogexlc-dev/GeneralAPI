// DefErrorAPI.h

#ifndef DEF_ERROR_API_H
    #define DEF_ERROR_API_H "NumCab: 2"

    // Errores definiciones

    //|======================================================================|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|======================================================================|//
    /* funciones portables */

    // LeerBit(...);
    typedef enum {
        LeerBit_Error_Indice_De_Bit_Invalido = 0x0002,

        EscribirBit_Error_Puntero_A_Byte_NULL = 0x01,
        EscribirBit_Error_Indice_De_Bit_Invalido,

        SacarDirectorioActual_Error_Punteros_NULLs = 0x01,
        SacarDirectorioActual_Error_Longitud_Corta,

        LimpiarBuffer_Error_Puntero_NULL = 0x01,

        CopiarBuffers_Error_Punteros_Buffers_NULLs = 0x01,
        CopiarBuffers_Error_Longitudes_Buffers_Cero,
        CopiarBuffers_Error_Solapamiento_Buffers_Destino_Origen,
        CopiarBuffers_Error_Solapamiento_Buffers_Origen_Destino,
        CopiarBuffers_Error_Mismos_Punteros_Origen_Destino,

        ComprobarListaDeTexto_Error_Longitud_Cero = 0x01,
        ComprobarListaDeTexto_Error_Inicio_Con_Cero,
        ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP1,
        ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP2,
        ComprobarListaDeTexto_Error_Etapa_No_Terminada_EXCEP3,
        ComprobarListaDeTexto_Error_Estructura_NULL,
        ComprobarListaDeTexto_Error_Puntero_De_Lista_De_Texto_C_NULL,
        ComprobarListaDeTexto_Error_Cantidad_De_Sizes_Cero,
        ComprobarListaDeTexto_Error_Lista_Sizes_Insuficientes,

        CompararBuffers_Error_Punteros_Buffers_NULL = 0x0001,
        CompararBuffers_Error_Longitudes_Ceros,

        InvertirBuffer_Error_Puntero_Buffer_NULL = 0x01,
        InvertirBuffer_Error_Longitud_Cero,
        InvertirBuffer_Error_Parametro_De_Unidad_Invalido,

        BuscarEnBuffer_Error_Puntero_Buffer_O_Elemento_NULL = 0x0001,
        BuscarEnBuffer_Error_Longitud_Buffer_O_Elemento_NULL,
        BuscarEnBuffer_Error_Posicion_De_Busqueda_Mayor_A_Longitud_Buffer,
        BuscarEnBuffer_Error_Longitud_Elemento_Mayor_A_Longitud_Buffer,
        BuscarEnBuffer_Error_Posicion_De_Busqueda_Fuera_De_Los_Limites,

        DesplazarBuffer_Error_Puntero_Buffer_NULL = 0x01,
        DesplazarBuffer_Error_Longitud_Es_Cero

    } FuncGeneralAPIError;

    //|============================================================================================================================================|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|============================================================================================================================================|//
    
    // en EntradaSalidaAPI:

    typedef enum {

        // CapturarTeclaUTF8(...)
        CapturarTeclaUTF8_Error_Puntero_NULL = 0x01,
        CapturarTeclaUTF8_Error_Escritos_Cero = 0x03,
        CapturarTeclaUTF8_Error_ReadConsoleInputW = 0x02,
        CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__Sin_KeyEvent = 0x05,
        CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__KeyDown_Falso = 0x06,
        CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__Suplente_No_Correspondiente = 0x07,
        CapturarTeclaUTF8_Error_GetStdHandle_Consola_Salida = 0x08,
        CapturarTeclaUTF8_Error_Lectura_De_Par_Suplente__ReadConsoleInputW = 0x09,

        // CambiarCodigoDePagina(...)
        CambiarCodigoDePagina_Error_Parametro_CodPag_Invalido = 0x7f,
        CambiarCodigoDePagina_Error_Parametro_Consola_Invalido = 0xff,
        CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_SetConsoleOutputCP = 0x01,
        CambiarCodigoDePagina_Error_CONSOLA_INPUT_SetConsoleCP = 0x02,
        CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_INPUT_SetConsoleOutputCP = 0x04,
        CambiarCodigoDePagina_Error_CONSOLA_OUTPUT_INPUT_SetConsoleCP = 0x08,

        // ObtenerCodigoDePagina(...)
        ObtenerCodigoDePagina_Error_Parametro_Puntero_NULL = 0x01,
        ObtenerCodigoDePagina_Error_GetConsoleCP_Entrada = 0x02,
        ObtenerCodigoDePagina_Error_GetConsoleOutputCP_Salida = 0x04,
        ObtenerCodigoDePagina_Error_CodPag_Entrada_Indeterminado = 0x08,
        ObtenerCodigoDePagina_Error_CodPag_Salida_Indeterminado = 0x10,

        // LimpiarConsola(...)
        LimpiarConsola_Error_Parametro_Invalido = 0xff,
        LimpiarConsola_Error_GetStdHandle_stdOut = 0x01,
        LimpiarConsola_Error_GetStdHandle_stdErr = 0x10,
        LimpiarConsola_Error_GetStdHandle_stdIn = 0xf1,
        LimpiarConsola_Error_stdIn_Sin_Consola = 0xf2,
        LimpiarConsola_Error_FlushConsoleInputBuffer_stdIn = 0xf3,
        LimpiarConsola_Error_stdOut_Sin_Consola = 0x02,
        LimpiarConsola_Error_stdErr_Sin_Consola = 0x20,
        LimpiarConsola_Error_GetConsoleScreenBufferInfo_stdOut = 0x03,
        LimpiarConsola_Error_FillConsoleCharacterA_stdOut = 0x04,
        LimpiarConsola_Error_FillConsoleAttribute_stdOut = 0x05,
        LimpiarConsola_Error_SetCursor_stdOut = 0x06,
        LimpiarConsola_Error_GetConsoleScreenBufferInfo_stdErr = 0x30,
        LimpiarConsola_Error_FillConsoleCharacterA_stdErr = 0x40,
        LimpiarConsola_Error_FillConsoleAttribute_stdErr = 0x50,
        LimpiarConsola_Error_SetCursor_stdErr = 0x60,

        // Entrada(...)
        Entrada_Error_Puntero_Estructura_NULL = 0x01,
        Entrada_Error_Puntero_BufferEntrada_NULL,
        Entrada_Error_LongitudBuffer_Menor_A_Dos,
        Entrada_Error_CapturarTeclaUTF8,
        Entrada_ErrorNOFATAL_Salida_Por_Tecla_Especial,
        Entrada_Error_LimpiarConsola,
        Entrada_Error_Escribir_Lista_De_Mensajes = 0x11,
        Entrada_Error_Longitud_Lista_Menor_A_Dos,
        Entrada_Error_Lista_Mensajes_Inicio_Con_Nulo,
        Entrada_Error_Lista_Mensajes_No_Termina_Con_Nulo,

        // Escribir(...)
        Escribir_Error_Param_Invalido = 0x01,
        Escribir_Error_Puntero_NULL,
        Escribir_ErrorNOFATAL_Escritos_No_Iguales = 0x05,
        Escribir_Error_GetStdHandle = 0x03,
        Escribir_Error_WriteFile,

        // CrearProceso(...)
        CrearProceso_Error_Estructura_Parametros_NULL = 0x0001,
        CrearProceso_Error_Estructura_Informacion_NULL,
        CrearProceso_Error_Direccion_NULL,
        CrearProceso_Error_Configuracion_Parametros_De_Flujos_Invalidos,
        CrearProceso_Error_CreateFileA_MANEJADOR_Invalido,
        CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdErr,
        CrearProceso_Error_GetHandleInformation_stdErr,
        CrearProceso_Error_DuplicateHandle_stdErr,
        CrearProceso_Error_stdErr_No_Heredable,
        CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdIn,
        CrearProceso_Error_GetHandleInformation_stdIn,
        CrearProceso_Error_DuplicateHandle_stdIn,
        CrearProceso_Error_stdIn_No_Heredable,
        CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdOut,
        CrearProceso_Error_GetHandleInformation_stdOut,
        CrearProceso_Error_DuplicateHandle_stdOut,
        CrearProceso_Error_stdOut_No_Heredable,
        CrearProceso_Error_InitializeProcThreadAttributeList_Caso_1,
        CrearProceso_Error_InitializeProcThreadAttributeList_Caso_2,
        CrearProceso_Error_InitializeProcThreadAttributeList_Caso_3,
        CrearProceso_Error_GetProcessHeap,
        CrearProceso_Error_HeapAlloc,
        CrearProceso_Error_InitializeProcThreadAttributeList_Caso_4,
        CrearProceso_Error_UpdateProcThreadAttribute,
        CrearProceso_Error_CreateProcessA,

        // CerrarManejador(...)
        CerrarManejador_Error_Manejador_Invalido = 0x02,
        CerrarManejador_Error_CloseHandle,

        // CerrarManejadoresDeProceso(...)
        CerrarManejadoresDeProceso_Error_Estructura_Informacion_NULL = 0x01,
        CerrarManejadoresDeProceso_Error_CloseHandle_Proceso,
        CerrarManejadoresDeProceso_Error_CloseHandle_Hilo,

        // TerminarProceso(...)
        TerminarProceso_Error_Parametro_Estructura_Null = 0x01,
        TerminarProceso_Error_TerminateProcess,
        TerminarProceso_Error_CerrarManejadorDeProceso,
        TerminarProceso_Error_WaitForSingleObject,
        TerminarProceso_ErrorNOFATAL_WaitForSingleObject_Identificador_No_Correspondiente,

        // EsperaDeTerminacion(...)
        EsperaDeTerminacion_Error_Parametro_Estructura_NULL = 0x0001,
        EsperaDeTerminacion_Error_GetExitCodeProcess,
        EsperaDeTerminacion_Error_WaitForSingleObject,
        EsperaDeTerminacion_Error_WaitForSingleObject_Codigo_Desconocido = 0x00ff

    } EntradaSalidaAPIError;

    //|============================================================================================================================================|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|============================================================================================================================================|//

    // En ProcesosAPI:

    typedef enum {

        // CrearProceso(...)
        CrearProceso_Error_Estructura_Parametros_NULL = 0x0001,
        CrearProceso_Error_Estructura_Informacion_NULL,
        CrearProceso_Error_Direccion_NULL,
        CrearProceso_Error_Configuracion_Parametros_De_Flujos_Invalidos,
        CrearProceso_Error_CreateFileA_MANEJADOR_Invalido,
        CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdErr,
        CrearProceso_Error_GetHandleInformation_stdErr,
        CrearProceso_Error_DuplicateHandle_stdErr,
        CrearProceso_Error_stdErr_No_Heredable,
        CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdIn,
        CrearProceso_Error_GetHandleInformation_stdIn,
        CrearProceso_Error_DuplicateHandle_stdIn,
        CrearProceso_Error_stdIn_No_Heredable,
        CrearProceso_Error_GetStdHandle_Configurar_Herencia_stdOut,
        CrearProceso_Error_GetHandleInformation_stdOut,
        CrearProceso_Error_DuplicateHandle_stdOut,
        CrearProceso_Error_stdOut_No_Heredable,
        CrearProceso_Error_InitializeProcThreadAttributeList_Caso_1,
        CrearProceso_Error_InitializeProcThreadAttributeList_Caso_2,
        CrearProceso_Error_InitializeProcThreadAttributeList_Caso_3,
        CrearProceso_Error_GetProcessHeap,
        CrearProceso_Error_HeapAlloc,
        CrearProceso_Error_InitializeProcThreadAttributeList_Caso_4,
        CrearProceso_Error_UpdateProcThreadAttribute,
        CrearProceso_Error_CreateProcessA,

        // CerrarManejador(...)
        CerrarManejador_Error_Manejador_Invalido = 0x02,
        CerrarManejador_Error_CloseHandle,

        // CerrarManejadoresDeProceso(...)
        CerrarManejadoresDeProceso_Error_Estructura_Informacion_NULL = 0x01,
        CerrarManejadoresDeProceso_Error_CloseHandle_Proceso,
        CerrarManejadoresDeProceso_Error_CloseHandle_Hilo,

        // TerminarProceso(...)
        TerminarProceso_Error_Parametro_Estructura_Null = 0x01,
        TerminarProceso_Error_TerminateProcess,
        TerminarProceso_Error_CerrarManejadorDeProceso,
        TerminarProceso_Error_WaitForSingleObject,
        TerminarProceso_ErrorNOFATAL_WaitForSingleObject_Identificador_No_Correspondiente,

        // EsperaDeTerminacion(...)
        EsperaDeTerminacion_Error_Parametro_Estructura_NULL = 0x0001,
        EsperaDeTerminacion_Error_GetExitCodeProcess,
        EsperaDeTerminacion_Error_WaitForSingleObject,
        EsperaDeTerminacion_Error_WaitForSingleObject_Codigo_Desconocido = 0x00ff

    } ProcesosAPIError;

    //|======================================================================|//
    //|IIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIIII|//
    //|======================================================================|//

    // funciones especificas:
    //=========================================================================
    typedef enum {
        Especif_LeerBit = 1,
        Especif_EscribirBit,
        Especif_SacarDirectorioActual,
        Especif_LimpiarBuffer,
        Especif_CopiarBuffer,
        Especif_ComprobarListaDeTexto,
        Especif_CompararBuffers,
        Especif_InvertirBuffer,
        Especif_CapturarTeclaUTF8 ,
        Especif_CambiarCodigoDePagina,
        Especif_ObtenerCodigoDePagina,
        Especif_LimpiarConsola,
        Especif_Entrada,
        Especif_Escribir,
        Especif_CrearProceso,
        Especif_CerrarManejador,
        Especif_CerrarManejadoresDeProceso,
        Especif_TerminarProceso,
        Especif_EsperaDeTerminacion
    } FuncionesEspecificas;

#endif
