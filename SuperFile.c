#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "General.h"
#include "FileHelper.h"
#include "CompressedFileHelper.h"
#include "SuperFile.h"
#include "Product.h"


int	saveSuperMarketToFile(const SuperMarket* pMarket, const char* fileName,
	const char* customersFileName)
{
	FILE* fp;
	fp = fopen(fileName, "wb");
	if (!fp) {
		printf("Error open supermarket file to write\n");
		return 0;
	}

	if (!writeStringToFile(pMarket->name, fp, "Error write supermarket name\n"))
	{
		fclose(fp);
		return 0;
	}

	if (!writeIntToFile(pMarket->productCount, fp, "Error write product count\n"))
	{
		fclose(fp);
		return 0;
	}

	for (int i = 0; i < pMarket->productCount; i++)
	{
		if (!saveProductToFile(pMarket->productArr[i], fp))
		{
			fclose(fp);
			return 0;
		}
	}

	fclose(fp);

	saveCustomersToTextFile(pMarket->customerArr, pMarket->customerCount, customersFileName);

	return 1;
}


int	loadSuperMarketFromFile(SuperMarket* pMarket, int compressed, 
	const char* fileName, const char* customersFileName)
{
	if (compressed)
		return loadSuperMarketFromFileCompressed(pMarket, fileName, customersFileName);
	return loadSuperMarketFromFileUncompressed(pMarket, fileName, customersFileName);
}

int	loadSuperMarketFromFileCompressed(SuperMarket* pMarket, const char* fileName,
	const char* customersFileName)
{
	FILE* fp = fopen(fileName, "rb");
	if (!fp) {
		perror("Failed to open file");
		return 0;
	}
	
	int productCount = readBits(fp, 10);
	int nameLength = readBits(fp, 6);

	// Read the supermarket name
	pMarket->name = readStringFromCompressedFile(fp, nameLength, "Error reading supermarket name\n");
	if (!pMarket->name) {
		fclose(fp);
		return 0;
	}

	// Allocate memory for the product array
	pMarket->productArr = (Product**)malloc(productCount * sizeof(Product*));
	if (!pMarket->productArr) {
		free(pMarket->name);
		fclose(fp);
		return 0;
	}

	pMarket->productCount = productCount;

	// Load each product from the file
	for (int i = 0; i < productCount; i++) {
		pMarket->productArr[i] = (Product*)malloc(sizeof(Product));
		if (!pMarket->productArr[i]) {
			// Clean up previously allocated memory
			for (int j = 0; j < i; j++) {
				free(pMarket->productArr[j]);
			}
			free(pMarket->productArr);
			free(pMarket->name);
			fclose(fp);
			return 0;
		}

		if (!loadProductFromCompressedFile(pMarket->productArr[i], fp)) {
			// Clean up on failure
			free(pMarket->productArr[i]);
			for (int j = 0; j < i; j++) {
				free(pMarket->productArr[j]);
			}
			free(pMarket->productArr);
			free(pMarket->name);
			fclose(fp);
			return 0;
		}
	}

	fclose(fp);

	pMarket->customerArr = loadCustomersFromTextFile(customersFileName, &pMarket->customerCount);
	if (!pMarket->customerArr)
		return 0;

	return 1;
}

int	loadSuperMarketFromFileUncompressed(SuperMarket* pMarket, const char* fileName,
	const char* customersFileName)
{
	FILE* fp;
	fp = fopen(fileName, "rb");
	if (!fp)
	{
		printf("Error open company file\n");
		return 0;
	}

	pMarket->name = readStringFromFile(fp, "Error reading supermarket name\n");
	if (!pMarket->name)
	{
		fclose(fp);
		return 0;
	}

	int count;

	if (!readIntFromFile(&count, fp, "Error reading product count\n"))
	{
		free(pMarket->name);
		fclose(fp);
		return 0;
	}

	pMarket->productArr = (Product**)malloc(count * sizeof(Product*));
	if (!pMarket->productArr)
	{
		free(pMarket->name);
		fclose(fp);
		return 0;
	}

	pMarket->productCount = count;

	for (int i = 0; i < count; i++)
	{
		pMarket->productArr[i] = (Product*)malloc(sizeof(Product));
		if (!pMarket->productArr[i])
		{
			free(pMarket->name);
			fclose(fp);
			return 0;
		}

		if (!loadProductFromFile(pMarket->productArr[i], fp))
		{
			free(pMarket->productArr[i]);
			free(pMarket->name);
			fclose(fp);
			return 0;
		}
	}


	fclose(fp);

	pMarket->customerArr = loadCustomersFromTextFile(customersFileName, &pMarket->customerCount);
	if (!pMarket->customerArr)
		return 0;

	return	1;

}

int	saveCustomersToTextFile(const Customer* customerArr, int customerCount, const char* customersFileName)
{
	FILE* fp;

	fp = fopen(customersFileName, "w");
	if (!fp) {
		printf("Error opening customers file to write\n");
		return 0;
	}

	fprintf(fp, "%d\n", customerCount);
	for (int i = 0; i < customerCount; i++)
		customerArr[i].vTable.saveToFile(&customerArr[i], fp);

	fclose(fp);
	return 1;
}

Customer* loadCustomersFromTextFile(const char* customersFileName, int* pCount)
{
	FILE* fp;

	fp = fopen(customersFileName, "r");
	if (!fp) {
		printf("Error open customers file to write\n");
		return NULL;
	}

	Customer* customerArr = NULL;
	int customerCount;

	fscanf(fp, "%d\n", &customerCount);

	if (customerCount > 0)
	{
		customerArr = (Customer*)calloc(customerCount, sizeof(Customer)); //cart will be NULL!!!
		if (!customerArr)
		{
			fclose(fp);
			return NULL;
		}

		for (int i = 0; i < customerCount; i++)
		{
			if (!loadCustomerFromFile(&customerArr[i], fp))
			{
				freeCustomerCloseFile(customerArr, i, fp);
				return NULL;
			}
		}
	}

	fclose(fp);
	*pCount = customerCount;
	return customerArr;
}


void freeCustomerCloseFile(Customer* customerArr, int count, FILE* fp)
{
	for (int i = 0; i < count; i++)
	{
		free(customerArr[i].name);
		customerArr[i].name = NULL;
		if (customerArr[i].pDerivedObj)
		{
			free(customerArr[i].pDerivedObj);
			customerArr[i].pDerivedObj = NULL;
		}
	}
	free(customerArr);
	fclose(fp);
}