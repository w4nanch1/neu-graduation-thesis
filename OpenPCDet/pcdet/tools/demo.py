import argparse
import glob
from pathlib import Path
import re

try:
    import open3d
    from visual_utils import open3d_vis_utils as V
    OPEN3D_FLAG = True
except:
    import mayavi.mlab as mlab
    from visual_utils import visualize_utils as V
    OPEN3D_FLAG = False

from flask import redirect
import numpy as np
import torch
import os 
from pcdet.config import cfg, cfg_from_yaml_file
from pcdet.datasets import DatasetTemplate
from pcdet.models import build_network, load_data_to_gpu
from pcdet.utils import common_utils
# from eval_utils.coalEval import calculate_mAP

class DemoDataset(DatasetTemplate):
    def __init__(self, dataset_cfg, class_names, training=True, root_path=None, logger=None, ext='.txt'):
        super().__init__(
        dataset_cfg=dataset_cfg, class_names=class_names, training=training, root_path=root_path, logger=logger
        )
        self.root_path = root_path
        self.ext = ext
        data_file_list = glob.glob(str(root_path / f'*{self.ext}')) \
            if self.root_path.is_dir() else [self.root_path]
        data_file_list.sort()
        self.sample_file_list = data_file_list

    def __len__(self):
        return len(self.sample_file_list)

    def __getitem__(self, index):
        if self.ext == '.txt':
            points = np.loadtxt(self.sample_file_list[index], dtype=np.float32).reshape(-1, 3)
        else:
            raise NotImplementedError

        input_dict = {
            'points': points,
            'frame_id': index,
        }

        data_dict = self.prepare_data(data_dict=input_dict)
        txtname = self.sample_file_list[index].split('/')[-1]
        return data_dict, txtname
    
def parse_config():
    parser = argparse.ArgumentParser(description='arg parser')
    parser.add_argument('--cfg_file', type=str, default='cfgs/coal_models/pointpilliar.yaml',
                    help='specify the config for demo')
    parser.add_argument('--data_path', type=str, default='demo_data',
                    help='specify the point cloud data file or directory')
    parser.add_argument('--ckpt', type=str, default=None, help='specify the pretrained model')
    parser.add_argument('--ext', type=str, default='.txt', help='specify the extension of your point cloud data file')
    args = parser.parse_args()

    cfg_from_yaml_file(args.cfg_file, cfg)
    return args, cfg

def main():
    args, cfg = parse_config()
    logger = common_utils.create_logger()
    logger.info('-----------------Quick Demo of OpenPCDet-------------------------')
    demo_dataset = DemoDataset(
        dataset_cfg=cfg.DATA_CONFIG, class_names=cfg.CLASS_NAMES, training=False,
        root_path=Path(args.data_path),  logger=logger)
    logger.info(f'Total number of samples: \t{len(demo_dataset)}')
    model = build_network(model_cfg=cfg.MODEL, num_class=len(cfg.CLASS_NAMES), dataset=demo_dataset)
    model.load_params_from_file(filename=args.ckpt, logger=logger, to_cpu=True)
    model.cuda()
    model.eval()
    with torch.no_grad():
        res_total = []
        cls_total = []
        labels_total = []
        for idx, (data_dict, txtname) in enumerate(demo_dataset):
            logger.info(f'Visualized sample index: \t{idx + 1}')
            data_dict = demo_dataset.collate_batch([data_dict])
            load_data_to_gpu(data_dict)
            pred_dicts, _ = model.forward(data_dict)

            # visulization 
            V.draw_scenes(
                points=data_dict['points'][:, 1:], ref_boxes=pred_dicts[0]['pred_boxes'],
                ref_scores=pred_dicts[0]['pred_scores'], ref_labels=pred_dicts[0]['pred_labels']
            )
            if not OPEN3D_FLAG:
                mlab.show(stop=True)

            ## save results and labels into test_results folder
            res = pred_dicts[0]['pred_boxes'].cpu().numpy()
            cls_labels = pred_dicts[0]['pred_labels'].cpu().numpy()
            respath = './test_results/results/' + txtname
            labelpath = './test_results/classes/' + txtname
            np.savetxt(respath, res, fmt='%2d')
            np.savetxt(labelpath, cls_labels, fmt='%d')

            res_total.append(res.tolist())
            cls_total.append(cls_labels.tolist())

        #     labelPath = '../data/coal/testing/labels/'
        #     labelname = os.listdir(labelPath)
        #     if txtname in labelname:
        #         with open(labelPath + txtname, 'r') as f:
        #             data = f.readlines()
        #             nums=[]
        #             clses=[]
        #             for d in data:
        #                 parts = d.split()
        #                 nums.append([float(part) for part in parts[:-1]])
        #                 clses.append(1 if parts[-1] == 'coal' else 0)
        #             labels_total.append(nums)
        #     else:
        #         raise FileNotFoundError('can not find file in labelDir, name is :', txtname)
        # print(res_total)
        # print(labels_total)
        # print(cls_total)
        # mAP = calculate_mAP(res_total, labels_total, cls_total)
        # print('mAP is : ', mAP)
    logger.info('Demo done.')

if __name__ == '__main__':
    main()