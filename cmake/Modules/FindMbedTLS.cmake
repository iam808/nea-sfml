if(TARGET mbedtls AND TARGET mbedx509 AND TARGET mbedcrypto)
	set(MbedTLS_FOUND TRUE)
	set(MBEDTLS_FOUND TRUE)

	set(MBEDTLS_INCLUDE_DIR "${FETCHCONTENT_BASE_DIR}/mbedtls-src/include")
	set(MBEDTLS_INCLUDE_DIRS "${MBEDTLS_INCLUDE_DIR}")
	set(MBEDTLS_LIBRARY mbedtls)
	set(MBEDX509_LIBRARY mbedx509)
	set(MBEDCRYPTO_LIBRARY mbedcrypto)
	set(MBEDTLS_LIBRARIES mbedtls mbedx509 mbedcrypto)

	if(NOT TARGET libssh2::mbedcrypto)
		add_library(libssh2::mbedcrypto INTERFACE IMPORTED)
		set_property(TARGET libssh2::mbedcrypto PROPERTY
			INTERFACE_LINK_LIBRARIES "mbedtls;mbedx509;mbedcrypto")
	endif()
endif()
