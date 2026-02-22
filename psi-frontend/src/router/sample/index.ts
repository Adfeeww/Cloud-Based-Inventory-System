const routes = [
  {
    path: '/sample',
    name: 'Sample',
    redirect: { path: '/sample/file' },
    component: () => import('@/views/sample/SampleView.vue'),
    children: [
      {
        name: 'sfile',
        path: '/sample/file',
        component: () => import('@/views/sample/file/FileUpload.vue')
      },
      {
        name: 'sexcel',
        path: '/sample/excel',
        component: () => import('@/views/sample/excel/Excel.vue')
      },
      {
        name: 'sprint',
        path: '/sample/print',
        component: () => import('@/views/sample/print/Print.vue')
      },
      {
        name: 'seditor',
        path: '/sample/editor',
        component: () => import('@/views/sample/editor/Editor.vue')
      },
      {
        name: 'spdf',
        path: '/sample/pdfobject',
        component: () => import('@/views/sample/pdfobject/PdfObject.vue')
      },
      {
        name: 'secharts',
        path: '/sample/echarts',
        component: () => import('@/views/sample/echarts/Echarts.vue')
      },
      {
        name: 'sformcreate',
        path: '/sample/formcreate',
        component: () => import('@/views/sample/formcreate/FormCreate.vue')
      },
      {
        name: 'sflow',
        path: '/sample/flow',
        component: () => import('@/views/sample/flow/Flow.vue')
      },
      {
        name: 'smytable',
        path: '/sample/mytable',
        component: () => import('@/views/sample/mytable/Index.vue')
      },
      {
        name: 'smyform',
        path: '/sample/myform',
        component: () => import('@/views/sample/myform/Index.vue')
      },
      {
        name: 'smysearch',
        path: '/sample/mysearch',
        component: () => import('@/views/sample/mysearch/Index.vue')
      },
      {
        name: 'smydialog',
        path: '/sample/mydialog',
        component: () => import('@/views/sample/mydialog/Index.vue')
      },
      {
        name: 'sinputlist',
        path: '/sample/inputlist',
        component: () => import('@/views/sample/inputList/InputListTest.vue')
      },
      {
        name: 'soperationbuttons',
        path: '/sample/operationbuttons',
        component: () => import('@/views/sample/demo/OperationButtonsDemo.vue')
      },
      {
        name: 'sdocumentform',
        path: '/sample/documentform',
        component: () => import('@/components/documentform/DocumentForm.vue')
      },
      // 数据表格组件示例
      {
        name: 'sdatatable',
        path: '/sample/datatable',
        component: () => import('@/views/sample/datatable/Index.vue')
      },
      {
        name: 'smydatatable',
        path: '/sample/mydatatable',
        component: () => import('@/views/sample/mydatatable/Index.vue')
      },
      {
        name: 'sampleReportButtonTable',
        path: '/sample/reportButtonTable',
        component: () => import('@/views/sample/reportButtonTable/reportButtonTable.vue')
      },
      {
        name: 'sampleReportDetail',
        path: '/sample/reportButtonTable/detail',
        component: () => import('@/views/sample/reportButtonTable/reportDetail.vue')
      },
      {
        name: 'snormaltable',
        path: '/sample/normaltable',
        component: () => import('@/views/sample/normalTable/Index.vue')
      }
    ]
  }
]

export default routes
