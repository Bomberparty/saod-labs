import PyPDF2
import sys

def cut_pdf(start_page, stop_page):
    # Открываем исходный PDF-файл
    with open('/home/brpxd/projects/.repos/saod-labs/docs/Initial/experiment.pdf', 'rb') as file:
        # Создаем объект PdfReader
        reader = PyPDF2.PdfReader(file)

        # Создаем новый PDF-файл для записи выбранных страниц
        writer = PyPDF2.PdfWriter()

        # Определяем диапазон страниц для извлечения (в данном примере с 1 по 3 страницу)
        pages_to_extract = [i for i in range(start_page, stop_page + 1)]

        # Перебираем страницы из выбранного диапазона
        for page_num in pages_to_extract:
            # Получаем объект страницы
            page = reader.pages[page_num]
            # Добавляем страницу в новый PDF-файл
            writer.add_page(page)

        # Открываем новый PDF-файл для записи
        with open('extracted_pages.pdf', 'wb') as output_file:
            # Записываем новый PDF-файл с выбранными страницами
            writer.write(output_file)
        print('Страницы успешно извлечены в файл extracted_pages.pdf')

    
if __name__ == "__main__":
    cut_pdf(int(sys.argv[1]), int(sys.argv[2]))